"""Verify a stable batch and optionally commit and push a Phase 2 checkpoint."""
import argparse
import hashlib
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import verify_match as vm
from phase2_metrics import source_delta, verified_extensions

OUT = Path("build/phase2")
PROGRESS = "dashboard/data/progress.json"


def git(*args):
    return subprocess.check_output(["git", *args]).decode().strip()


def run(*args):
    subprocess.run([sys.executable, "tools/" + args[0] + ".py", *args[1:]], check=True)


def changes():
    return sorted(set(git("diff", "--no-renames", "--name-only", "HEAD").splitlines()
                      + git("ls-files", "--others", "--exclude-standard").splitlines()))


def snapshot():
    return {p: hashlib.sha256(Path(p).read_bytes()).digest() if Path(p).is_file() else None
            for p in changes() if p not in (PROGRESS, "dashboard/data/drafts.json")}


def check_merges(head, merged, files, owners):
    """Every annotation in a retired source file must move to a verified unit."""
    for path in merged:
        if not path.startswith("src/") or not path.endswith(".cpp"):
            raise ValueError(f"Expected a merged source unit: {path}")
        original = vm.parse_source_directives(git("show", f"{head}:{path}"))[3]
        if not original:
            raise ValueError(f"No functions to merge in {path}")
        for d in original:
            owner = owners.get(int(d["va"], 16))
            if not owner or owner.as_posix() not in files:
                raise ValueError(f"Missing merge destination for {d['va']} from {path}")


def check_modified_units(head, files, owners, *, extensions=None):
    """Require each old entry or its fully verified extension in the same unit."""
    retained = {}
    if extensions:
        import pefile
        from extract_functions import confirmed_operand_sites

        image = pefile.PE(vm.load_config()["binary_path"], fast_load=True)
        try:
            confirmed_operand_sites(image, image.OPTIONAL_HEADER.ImageBase,
                                    vm.ROOT / "config/operand_sites.tsv")
        finally:
            image.close()
        retained = {mid: owners[start].as_posix() for start, mid in extensions.items()}
    modified = git("diff", "--name-only", "--no-renames", "--diff-filter=M",
                   head, "--", "src").splitlines()
    for path in sorted(set(modified).intersection(files)):
        previous = vm.parse_source_directives(git("show", f"{head}:{path}"))[3]
        for item in previous:
            va = int(item["va"], 16)
            if va not in owners and retained.get(va) != path:
                raise ValueError(f"Missing previous function {item['va']} from modified file {path}")


def check_all_references():
    """Read the freshly verified objects concurrently. Only the resolved scan writes reports."""
    scans = [
        ("--all-coff", "--imports-only"),
        ("--all-coff", "--local-labels-only"),
        ("--all-coff", "--resolved-only", "--require-script-cleanup",
         "--report", str(OUT / "references.txt"), "--conflict-report", str(OUT / "conflicts.json")),
        ("--all-ltcg",),
    ]

    def scan(options):
        return subprocess.run([sys.executable, "tools/check_data_refs.py", *options],
                              capture_output=True)

    with ThreadPoolExecutor(max_workers=len(scans)) as pool:
        results = list(pool.map(scan, scans))
    # Preserve command order and show diagnostics from every scan before raising.
    for result in results:
        sys.stdout.buffer.write(result.stdout)
        sys.stderr.buffer.write(result.stderr)
    for result in results:
        result.check_returncode()


def check_new_references(added, owners):
    """Unlinked objects retain symbol addends, including offsets into shared arrays."""
    files = {owners[int(va, 16)] for va in added}
    coff = {file for file in files if not vm.parse_directives(file)[2]}
    addresses = sorted(va for va in added if owners[int(va, 16)] in coff)
    if addresses:
        options = [arg for va in addresses for arg in ("--va", va)]
        run("check_data_refs", *options, *sorted(coff))
    print(f"New functions with COFF reference checks: {len(addresses)} of {len(added)}")


def sdk_delta(before, after, owners):
    previous = before.get("verified_sdk", {})
    current = after.get("verified_sdk", {})
    if not previous.items() <= current.items():
        raise ValueError("Previously verified SDK functions changed size or disappeared")
    base = int(after["meta"]["image_base"], 16)
    rows = {hex(base + r[0]): r for r in after["functions"]}
    if any(va not in rows or rows[va][3] != 4 or rows[va][1] != size
           for va, size in current.items()):
        raise ValueError("SDK matches disagree with the function catalog")
    game = {int(va, 16) for va, row in rows.items() if row[3] in (1, 2)}
    if game | {int(va, 16) for va in current} != set(owners):
        raise ValueError("Dashboard and verified source coverage differ")
    return current.keys() - previous.keys()


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--export-drafts", action="store_true",
                    help="Refresh public draft metrics from the local scan after verification")
    ap.add_argument("--publish", action="store_true")
    ap.add_argument("--merged", nargs="+", default=[], help="Retired source units merged into this batch")
    ap.add_argument("--include", nargs="*", default=[], help="Additional reviewed files to include")
    opts = ap.parse_args()
    if git("branch", "--show-current") != "main":
        ap.error("Expected main")
    OUT.mkdir(exist_ok=True, parents=True)
    head = git("rev-parse", "HEAD")
    before = json.loads(git("show", f"HEAD:{PROGRESS}"))
    state = snapshot()
    other = [f for f in state if not f.startswith("src/") and f not in opts.include]
    removed = {f for f, digest in state.items() if digest is None}
    if other or removed != set(opts.merged):
        ap.error(f"Review unrelated changes {other} or deleted units {sorted(removed)}")
    run("deferred_work", "--check-only")
    files = [f for f in state if f.endswith(".cpp") and f not in removed]
    if files:
        run("verify_match", "--check-only", *files)
        run("audit_relocs", "--compile", "--strict", *files)
    owners = {}
    for file in Path("src").rglob("*.cpp"):
        for directive in vm.parse_directives(file)[3]:
            va = int(directive["va"], 16)
            if va in owners:
                raise ValueError(f"Duplicate {va:#x} in {file} and {owners[va]}")
            owners[va] = file
    check_merges(head, removed, files, owners)
    audit = OUT / "audit.json"
    run("audit_relocs", "--compile", "--strict", "--json", str(audit))
    run("verify_match", "--quiet")
    check_all_references()
    run("audit_linked_refs", "--report", str(OUT / "linked_references.txt"))
    results = json.loads(Path("build/match_results.json").read_text())
    checked = json.loads(audit.read_text())
    if (results["compile_errors"] or checked["incomplete"] or
            checked["audited_funcs"] != len(owners) or results["total_exact"] != len(owners) or
            {int(k, 16) for k, v in results["functions"].items() if v["exact"]} != set(owners)):
        raise ValueError("Coverage of the full verification and relocation audit differs")
    after = json.loads(Path(PROGRESS).read_text())
    added, size, recovered, expanded = source_delta(head, before, after)
    check_modified_units(head, files, owners, extensions=verified_extensions(before, after))
    sdk = sdk_delta(before, after, owners)
    check_new_references(added | expanded | sdk, owners)
    if sdk:
        print(f"Verified {len(sdk)} new SDK functions outside game coverage")
    if expanded:
        print(f"Reverified extended functions: {sorted(expanded)}")
    count = len(added)
    print(f"Already implemented functions newly catalogued: {recovered}")
    print(f"Added {count} game functions and {size:,} bytes, {len(owners):,} unique addresses")
    run("deferred_work")
    exports = [PROGRESS]
    if opts.export_drafts:
        run("export_draft_data")
        if "dashboard/data/drafts.json" in changes():
            exports.append("dashboard/data/drafts.json")
    if not opts.publish:
        return
    if count <= 0 or size <= 0 or snapshot() != state or head != git("rev-parse", "HEAD"):
        raise ValueError("No gain or working tree changed during verification")
    git("add", "--", *state, *exports)
    subprocess.run(["git", "diff", "--cached", "--check"], check=True)
    if snapshot() != state or set(git("diff", "--cached", "--no-renames", "--name-only").splitlines()) != set(state) | set(exports):
        raise ValueError("Staged files changed during verification")
    print(git("commit", "-m", f"Match {count} more game functions covering {size:,} bytes"))
    subprocess.run(["git", "push", "origin", "main"], check=True)


if __name__ == "__main__":
    main()

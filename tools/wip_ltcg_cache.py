"""Optional LTCG extraction cache. Run as a launcher with --incremental."""
from contextlib import suppress
import hashlib
from importlib.metadata import PackageNotFoundError, version
import inspect
import json
from pathlib import Path
import sys
import tempfile

import verify_match as vm


def _encode_bytes(value):
    if isinstance(value, bytes):
        return {"$bytes": value.hex()}
    if isinstance(value, bytearray):
        return {"$bytearray": value.hex()}
    raise TypeError(f"Unsupported cached value: {type(value).__name__}")


def _decode_bytes(value):
    if value.keys() == {"$bytes"}:
        return bytes.fromhex(value["$bytes"])
    if value.keys() == {"$bytearray"}:
        return bytearray.fromhex(value["$bytearray"])
    return value


class LtcgExtractionCache:
    """Cache extracted symbols independently of the dashboard's build stamps."""

    def __init__(self, directory, fingerprint, parser):
        self.directory = directory
        self.fingerprint = fingerprint
        self.parser = parser
        self.parser_version = (
            2,
            hashlib.sha256(Path(vm.__file__).read_bytes()).hexdigest(),
            version("pefile"),
            version("capstone"),
        )

    def extract(self, dll, link_map, directives, product_digest):
        try:
            identity = json.dumps([self.parser_version, product_digest, directives], sort_keys=True)
        except (ValueError, TypeError):
            return self.parser(dll, link_map, directives)
        key = hashlib.sha256(identity.encode("utf-8")).hexdigest()
        name = hashlib.sha256(str(dll).encode("utf-8")).hexdigest()
        path = self.directory / f"{name}.json"
        try:
            header, payload = path.read_bytes().split(b"\n", 1)
            if header == self._header(key, payload):
                return json.loads(payload, object_hook=_decode_bytes)
        except (OSError, ValueError, TypeError):
            pass

        parsed = self.parser(dll, link_map, directives)
        self._store(path, key, parsed, dll, link_map, product_digest)
        return parsed

    @staticmethod
    def _header(key, payload):
        return f"{key} {hashlib.sha256(payload).hexdigest()}".encode("ascii")

    def _store(self, path, key, bodies, dll, link_map, product_digest):
        pending = None
        try:
            # Avoid storing an extraction under a product that changed while the parser ran.
            if product_digest != self.fingerprint([dll, link_map]):
                return
            payload = json.dumps(bodies, default=_encode_bytes, separators=(",", ":")).encode("utf-8")
            if json.loads(payload, object_hook=_decode_bytes) != bodies:
                return
            self.directory.mkdir(parents=True, exist_ok=True)
            with tempfile.NamedTemporaryFile(dir=self.directory, delete=False) as output:
                pending = Path(output.name)
                output.write(self._header(key, payload) + b"\n")
                output.write(payload)
            pending.replace(path)
        except (OSError, ValueError, TypeError):
            # An unavailable cache must not affect draft qualification.
            pass
        finally:
            if pending is not None:
                with suppress(OSError):
                    pending.unlink(missing_ok=True)


def main():
    """Run the ordinary dashboard with a process-local extraction cache."""
    import wip_dashboard as dashboard

    if "--incremental" not in sys.argv[1:] or {"-h", "--help"}.intersection(sys.argv[1:]):
        return dashboard.main()

    try:
        parser = dashboard.vm.parse_ltcg_dll
        signature = inspect.signature(parser)
    except (AttributeError, TypeError, ValueError):
        return dashboard.main()
    if (tuple(signature.parameters) != ("dll_path", "map_path", "directives")
            or any(p.kind != inspect.Parameter.POSITIONAL_OR_KEYWORD for p in signature.parameters.values())):
        return dashboard.main()

    try:
        directory = dashboard.ROOT / dashboard.vm.load_config()["paths"]["build_dir"] / "obj" / "_wip_extract"
        cache = LtcgExtractionCache(directory, dashboard.fingerprint, parser)
    except (AttributeError, KeyError, OSError, PackageNotFoundError, TypeError, ValueError):
        return dashboard.main()

    def cached_parser(dll_path, map_path, directives=()):
        try:
            digest = dashboard.fingerprint([dll_path, map_path])
        except (OSError, TypeError):
            return parser(dll_path, map_path, directives)
        return cache.extract(dll_path, map_path, directives, digest)

    dashboard.vm.parse_ltcg_dll = cached_parser
    try:
        return dashboard.main()
    finally:
        dashboard.vm.parse_ltcg_dll = parser


if __name__ == "__main__":
    main()

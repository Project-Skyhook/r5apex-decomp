"""Run small independent x64 codegen probes with the project compiler."""
from pathlib import Path
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_64
import verify_match as vm


STRIDES = (1, 2, 4, 8, 16, 64, 256)
COUNTS = range(2, 21)


def program():
    yield r'''
#define F extern "C" __declspec(noinline)
typedef unsigned U;
F U indexed(const U* p, U n) {
    U s = 0;
    for (U i = 0; i < n; ++i) s += p[i];
    return s;
}
F U counted(const U* p, U n) {
    U s = 0, i = 0;
    while (i < n) { s += p[i]; ++i; }
    return s;
}
F U pointer_loop(const U* p, U n) {
    U s = 0;
    while (n) { s += *p++; --n; }
    return s;
}
F float square_ratio(float x) { return x / x; }
F float mul_zero(float x) { return x * 0.0f; }
#pragma float_control(precise, on, push)
F float precise_zero(float x) { return x * 0.0f; }
#pragma float_control(pop)
'''
    for i in range(max(COUNTS)):
        yield f'extern "C" int handler{i}(U);'
    for stride in STRIDES:
        for n in COUNTS:
            yield f'F int sw_{stride}_{n}(U x) {{ switch(x) {{'
            for i in range(n):
                yield f'case {i * stride}: return handler{i}(x);'
            yield 'default: return -1; } }'


def main():
    compiler, vc, _ = vm.find_msvc_cl(None)
    if not compiler:
        raise SystemExit("MSVC unavailable")
    print(compiler)
    default = vm.load_config()["expected_compiler"]["default_flags"]
    print(" ".join(default))
    decoder = Cs(CS_ARCH_X86, CS_MODE_64)
    with tempfile.TemporaryDirectory() as folder:
        source = Path(folder) / "probe.cpp"
        obj = source.with_suffix(".obj")
        source.write_text("\n".join(program()), encoding="ascii")
        for extra, remove in [([], []), (["/Os"], ["/Ot"]), (["/fp:precise"], ["/fp:fast"]),
                              (["/d2SSAOptimizer-"], [])]:
            flags = [f for f in default if f not in remove] + extra
            ok, msg = vm.compile_unit(compiler, vc, source, obj, flags, [])
            if not ok:
                raise SystemExit(msg)
            functions = vm.parse_coff_obj(obj)

            def code(name):
                return functions[name]["bytes"]

            def instructions(name):
                return [(m, op) for _, _, m, op in decoder.disasm_lite(code(name), 0)]

            print(" ".join(extra) or "default")
            for name in ("indexed", "counted", "pointer_loop"):
                print(name, len(code(name)), "same as indexed", code(name) == code("indexed"))
            for name in ("square_ratio", "mul_zero", "precise_zero"):
                print(name, instructions(name))
            for stride in STRIDES:
                counts = [n for n in COUNTS if any(m == "jmp" and ("[" in op or op.startswith("r"))
                          for m, op in instructions(f"sw_{stride}_{n}"))]
                print("indirect jmp, stride", stride, counts)


if __name__ == "__main__":
    main()

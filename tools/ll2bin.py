#!/usr/bin/env python3
"""Verify LLVM IR, emit a native object with llvmlite, and link it with cc."""

import os
import subprocess
import sys
import tempfile

try:
    import llvmlite.binding as llvm
except ImportError as error:
    print(f"llvmlite indisponivel: {error}", file=sys.stderr)
    sys.exit(1)


def compile_ir(source, executable):
    with open(source, encoding="utf-8") as stream:
        module = llvm.parse_assembly(stream.read())
    module.verify()

    llvm.initialize_native_target()
    llvm.initialize_native_asmprinter()
    target = llvm.Target.from_default_triple()
    machine = target.create_target_machine(reloc="pic")
    module.triple = machine.triple
    module.data_layout = str(machine.target_data)

    with tempfile.TemporaryDirectory() as directory:
        object_file = os.path.join(directory, "program.o")
        runtime = os.path.join(os.path.dirname(os.path.dirname(__file__)),
                               "runtime", "ms_runtime.c")
        output_directory = os.path.dirname(os.path.abspath(executable))
        fd, temporary_executable = tempfile.mkstemp(
            prefix=".morena-", dir=output_directory
        )
        os.close(fd)
        os.unlink(temporary_executable)
        with open(object_file, "wb") as stream:
            stream.write(machine.emit_object(module))
        try:
            subprocess.run(
                [os.environ.get("CC", "cc"), object_file, runtime, "-lm",
                 "-o", temporary_executable],
                check=True,
            )
            os.replace(temporary_executable, executable)
        finally:
            if os.path.exists(temporary_executable):
                os.unlink(temporary_executable)


if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(f"Usage: {sys.argv[0]} <input.ll> <output-executable>", file=sys.stderr)
        sys.exit(2)
    try:
        compile_ir(sys.argv[1], sys.argv[2])
    except Exception as error:
        print(f"erro ao gerar executavel: {error}", file=sys.stderr)
        sys.exit(1)

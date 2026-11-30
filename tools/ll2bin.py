#!/usr/bin/env python3
"""Verify LLVM IR, emit a native object with llvmlite, and link it with cc."""

import os
import subprocess
import sys
import tempfile

import llvmlite.binding as llvm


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
        with open(object_file, "wb") as stream:
            stream.write(machine.emit_object(module))
        subprocess.run(
            [os.environ.get("CC", "cc"), object_file, runtime, "-lm",
             "-o", executable],
            check=True,
        )


if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(f"Usage: {sys.argv[0]} <input.ll> <output-executable>", file=sys.stderr)
        sys.exit(2)
    compile_ir(sys.argv[1], sys.argv[2])

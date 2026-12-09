//===-- JVMAsmPrinter.cpp - JVM Bytecode/Jasmin Assembly Writer -*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file contains the assembly printer for the JVM target backend,
// outputting human-readable JVM bytecode/Jasmin format assembly instructions.
//
//===----------------------------------------------------------------------===//

#include "TargetInfo/JVMTargetInfo.h"
#include "llvm/CodeGen/AsmPrinter.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstr.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Module.h"
#include "llvm/MC/MCStreamer.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

#define DEBUG_TYPE "jvm-asm-printer"

namespace {

class JVMAsmPrinter : public AsmPrinter {
  bool EmittedClassHeader = false;

public:
  explicit JVMAsmPrinter(TargetMachine &TM,
                         std::unique_ptr<MCStreamer> Streamer)
      : AsmPrinter(TM, std::move(Streamer)) {}

  StringRef getPassName() const override { return "JVM Assembly Printer"; }

  void emitClassHeader(const Module *M) {
    if (EmittedClassHeader)
      return;
    EmittedClassHeader = true;

    SmallString<128> Header;
    raw_svector_ostream OS(Header);
    StringRef ModuleName = M ? M->getModuleIdentifier() : "JVMModule";
    if (ModuleName.empty() || ModuleName == "<stdin>")
      ModuleName = "Main";

    OS << "; --- Jasmin JVM Assembly Output ---\n";
    OS << ".class public " << ModuleName << "\n";
    OS << ".super java/lang/Object\n\n";
    OutStreamer->emitRawText(Header);
  }

  void emitFunctionHeader() {
    SmallString<128> Header;
    raw_svector_ostream OS(Header);
    const Function &F = MF->getFunction();

    OS << ".method public static " << F.getName() << "()V\n";
    OS << "  .limit stack 16\n";
    OS << "  .limit locals 16\n";
    OutStreamer->emitRawText(Header);
  }

  void emitInstruction(const MachineInstr *MI) override {
    SmallString<128> Str;
    raw_svector_ostream OS(Str);
    OS << "  ";
    MI->print(OS);
    OutStreamer->emitRawText(Str);
  }

  bool runOnMachineFunction(MachineFunction &MF) override {
    SetupMachineFunction(MF);
    emitClassHeader(MF.getFunction().getParent());
    emitFunctionHeader();
    emitFunctionBody();

    SmallString<32> Footer;
    raw_svector_ostream OS(Footer);
    OS << ".end method\n\n";
    OutStreamer->emitRawText(Footer);
    return false;
  }
};

} // end anonymous namespace

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeJVMAsmPrinter() {
  RegisterAsmPrinter<JVMAsmPrinter> X(getTheJVMTarget());
}

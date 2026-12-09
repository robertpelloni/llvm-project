//===-- JVMCallingConv.td - Calling Conventions for JVM ---*- tablegen -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This describes the calling conventions for the JVM architecture.
//
//===----------------------------------------------------------------------===//

//===----------------------------------------------------------------------===//
// JVM Return Value Calling Convention
//===----------------------------------------------------------------------===//
def RetCC_JVM : CallingConv<[
  CCIfType<[i32], CCAssignToReg<[R0]>>,
  CCIfType<[i64], CCAssignToReg<[L0]>>,
  CCIfType<[f32], CCAssignToReg<[F0]>>,
  CCIfType<[f64], CCAssignToReg<[D0]>>
]>;

//===----------------------------------------------------------------------===//
// JVM Argument Calling Convention
//===----------------------------------------------------------------------===//
def CC_JVM : CallingConv<[
  // Promote i1/i8/i16 arguments to i32
  CCIfType<[i1, i8, i16], CCPromoteToType<i32>>,

  // Pass integer arguments in registers R0-R3, otherwise stack
  CCIfType<[i32], CCAssignToReg<[R0, R1, R2, R3]>>,
  CCIfType<[i64], CCAssignToReg<[L0, L1]>>,

  // Pass arguments on the stack if registers are exhausted
  CCAssignToStack<4, 4>
]>;

/*
 * Copyright (c) 1998, 2019, Oracle and/or its affiliates. All rights reserved.
 * Copyright (c) 2014, Red Hat Inc. All rights reserved.
 * DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
 *
 * This code is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License version 2 only, as
 * published by the Free Software Foundation.
 *
 * This code is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * version 2 for more details (a copy is included in the LICENSE file that
 * accompanied this code).
 *
 * You should have received a copy of the GNU General Public License version
 * 2 along with this work; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 * Please contact Oracle, 500 Oracle Parkway, Redwood Shores, CA 94065 USA
 * or visit www.oracle.com if you need additional information or have any
 * questions.
 *
 */

#ifndef CPU_AARCH64_INTERPRETERRT_AARCH64_HPP
#define CPU_AARCH64_INTERPRETERRT_AARCH64_HPP

// This is included in the middle of class Interpreter.
// Do not include files here.

// native method calls

class SignatureHandlerGenerator: public NativeSignatureIterator {
 private:
  MacroAssembler* _masm;
  unsigned int _num_fp_args;
  unsigned int _num_int_args;
  int _stack_offset;
#ifdef __APPLE__
  // Natural size (bytes) of the current int-class stack argument for Apple's
  // packed C ABI: jboolean/jbyte=1, jchar/jshort=2, jint=4. Set by the do_*
  // overrides below and consumed (then reset to 4) by pass_int().
  unsigned _apple_stack_arg_bytes;
#endif

  void pass_int();
  void pass_long();
  void pass_float();
  void pass_double();
  void pass_object();

 public:
  // Creation
  SignatureHandlerGenerator(const methodHandle& method, CodeBuffer* buffer);

#ifdef __APPLE__
  // macOS/AArch64 packs subword native stack args at their natural size, so the
  // slot width must match the argument type (bool/byte=1, char/short=2). These
  // otherwise funnel through the type-agnostic pass_int(); record the size then
  // do the same work as the (private) base do_bool()/etc. so pass_int() packs
  // correctly. Mirrors NativeSignatureIterator::do_bool { pass_int(); ++; ++; }.
  void do_bool()  { _apple_stack_arg_bytes = 1; pass_int(); _jni_offset++; _offset++; }
  void do_byte()  { _apple_stack_arg_bytes = 1; pass_int(); _jni_offset++; _offset++; }
  void do_char()  { _apple_stack_arg_bytes = 2; pass_int(); _jni_offset++; _offset++; }
  void do_short() { _apple_stack_arg_bytes = 2; pass_int(); _jni_offset++; _offset++; }
#endif

  // Code generation
  void generate(uint64_t fingerprint);

  // Code generation support
  static Register from();
  static Register to();
  static Register temp();
};

#endif // CPU_AARCH64_INTERPRETERRT_AARCH64_HPP

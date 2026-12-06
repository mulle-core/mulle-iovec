//
//  mulle-iovec-private.h
//  mulle-iovec
//
//  Copyright (c) 2026 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//

#ifndef mulle__iovec_private_h__
#define mulle__iovec_private_h__

/*
 * Internal helpers, not part of the public API. They are exposed here so
 * that the test suite can verify argument-validation behavior directly.
 */

#include "mulle-iovec.h"

MULLE__IOVEC_GLOBAL
int      mulle_iovec_validate_arguments( struct mulle_iovec *iov, int iovcnt);

MULLE__IOVEC_GLOBAL
size_t   mulle_iovec_get_length( struct mulle_iovec *iov, int iovcnt);

/*
 * Testing hook for the Windows backend: limits how many bytes a single
 * ReadFile/WriteFile transfer may cover. 0 or > MAXDWORD resets it to
 * MAXDWORD. Only available on Windows.
 */
#ifdef _WIN32
MULLE__IOVEC_GLOBAL
void     mulle_iovec_windows_set_max_transfer( size_t value);
#endif

#endif

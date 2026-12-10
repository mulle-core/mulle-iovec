//
//  mulle-iovec.h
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

#ifndef mulle__iovec_h__
#define mulle__iovec_h__

#include "include.h"

#include <stdint.h>

#include <stddef.h>
#include <errno.h>
#include <sys/types.h>


struct mulle_iovec
{
   void   *iov_base;
   size_t iov_len;
};


#if defined( __unix__) || defined( __APPLE__) || defined( __linux__)
# include <sys/uio.h>
# include <stddef.h>

# define MULLE_IOVEC_NATIVE   1

// Compile-time assertions to ensure mulle_iovec is compatible with system iovec
_Static_assert( sizeof( struct mulle_iovec) == sizeof( struct iovec),
                "struct mulle_iovec size must match struct iovec");
_Static_assert( offsetof( struct mulle_iovec, iov_base) == offsetof( struct iovec, iov_base),
                "iov_base offset must match between mulle_iovec and iovec");
_Static_assert( offsetof( struct mulle_iovec, iov_len) == offsetof( struct iovec, iov_len),
                "iov_len offset must match between mulle_iovec and iovec");
_Static_assert( sizeof( ((struct mulle_iovec*)0)->iov_base) == sizeof( ((struct iovec*)0)->iov_base),
                "iov_base field size must match between mulle_iovec and iovec");
_Static_assert( sizeof( ((struct mulle_iovec*)0)->iov_len) == sizeof( ((struct iovec*)0)->iov_len),
                "iov_len field size must match between mulle_iovec and iovec");

static inline ssize_t
   mulle_readv( int fd, struct mulle_iovec *iov, int iovcnt)
{
   return( readv( fd, (struct iovec *) iov, iovcnt));
}


static inline ssize_t
   mulle_writev( int fd, struct mulle_iovec *iov, int iovcnt)
{
   return( writev( fd, (struct iovec *) iov, iovcnt));
}

#elif defined( _WIN32)
# include "mulle-iovec-windows.h"

# define MULLE_IOVEC_WINDOWS   1

static inline ssize_t
   mulle_readv( int fd, struct mulle_iovec *iov, int iovcnt)
{
   return( mulle_readv_windows( fd, iov, iovcnt));
}


static inline ssize_t
   mulle_writev( int fd, struct mulle_iovec *iov, int iovcnt)
{
   return( mulle_writev_windows( fd, iov, iovcnt));
}

#else
# define MULLE_IOVEC_EMULATED   1

MULLE__IOVEC_GLOBAL
ssize_t
   mulle_readv( int fd, struct mulle_iovec *iov, int iovcnt);

MULLE__IOVEC_GLOBAL
ssize_t
   mulle_writev( int fd, struct mulle_iovec *iov, int iovcnt);

#endif


/*
 * mulle_writev_all retries until every buffer has been written or an error
 * occurs. Unlike mulle_writev it never returns a short count; interrupted
 * operations are retried internally. It returns the total number of bytes
 * written, or -1 on error.
 */
static inline ssize_t
   mulle_writev_all( int fd, struct mulle_iovec *iov, int iovcnt)
{
   ssize_t             total = 0;
   ssize_t             n;
   struct mulle_iovec  *cur;

   cur = iov;
   while( iovcnt > 0)
   {
      n = mulle_writev( fd, cur, iovcnt);
      if( n < 0)
      {
         if( errno == EINTR)
            continue;
         return( total ? total : -1);
      }
      if( n == 0)
         break;

      total += n;
      while( n >= (ssize_t) cur->iov_len)
      {
         n    -= (ssize_t) cur->iov_len;
         cur++;
         iovcnt--;
         if( iovcnt <= 0)
            break;
      }
      if( iovcnt > 0)
      {
         cur->iov_base = (void *) ((char *) cur->iov_base + n);
         cur->iov_len -= (size_t) n;
      }
   }
   return( total);
}


/*
 *  (c) 2025 nat, Mulle kybernetiK
 *
 *  version:  major, minor, patch
 */
#define MULLE__IOVEC_VERSION  ((0UL << 20) | (8 << 8) | 1)


static inline unsigned int   mulle_iovec_get_version_major( void)
{
   return( MULLE__IOVEC_VERSION >> 20);
}


static inline unsigned int   mulle_iovec_get_version_minor( void)
{
   return( (MULLE__IOVEC_VERSION >> 8) & 0xFFF);
}


static inline unsigned int   mulle_iovec_get_version_patch( void)
{
   return( MULLE__IOVEC_VERSION & 0xFF);
}


MULLE__IOVEC_GLOBAL
uint32_t   mulle_iovec_get_version( void);


/*
 * The following files are auto-generated.
 * The _mulle-iovec-provide header is generated by
 * mulle-match-to-c during a reflect.
 */
#include "_mulle-iovec-provide.h"

/*
 * The versioncheck header can be generated with
 * mulle-project-dependency-versions, but it is optional.
 */
#ifdef __has_include
# if __has_include( "_mulle-iovec-versioncheck.h")
#  include "_mulle-iovec-versioncheck.h"
# endif
#endif

#endif

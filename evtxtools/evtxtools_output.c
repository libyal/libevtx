/*
 * Common output functions for the evtxtools
 *
 * Copyright (C) 2011-2027, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#include "evtxtools_i18n.h"
#include "evtxtools_libbfio.h"
#include "evtxtools_libcerror.h"
#include "evtxtools_libevtx.h"
#include "evtxtools_libexe.h"
#include "evtxtools_libfcache.h"
#include "evtxtools_libfdatetime.h"
#include "evtxtools_libfguid.h"
#include "evtxtools_libfvalue.h"
#include "evtxtools_libfwevt.h"
#include "evtxtools_libfwnt.h"
#include "evtxtools_libregf.h"
#include "evtxtools_libuna.h"
#include "evtxtools_libwrc.h"
#include "evtxtools_output.h"

/* Initializes output settings
 * Returns 1 if successful or -1 on error
 */
int evtxtools_output_initialize(
     int stdio_mode,
     libcerror_error_t **error )
{
	static char *function = "evtxtools_output_initialize";

#if !defined( __BORLANDC__ )
	size_t buffer_size    = 0;
#endif

	if( ( stdio_mode != _IOFBF )
	 && ( stdio_mode != _IOLBF )
	 && ( stdio_mode != _IONBF ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE,
		 "%s: unsupported standard IO mode.",
		 function );

		return( -1 );
	}
#if !defined( __BORLANDC__ )
	if( stdio_mode != _IONBF )
	{
		buffer_size = BUFSIZ;
	}
	if( setvbuf(
	     stdout,
	     NULL,
	     stdio_mode,
	     buffer_size ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set IO mode of stdout.",
		 function );

		return( -1 );
	}
	if( setvbuf(
	     stderr,
	     NULL,
	     stdio_mode,
	     buffer_size ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set IO mode of stderr.",
		 function );

		return( -1 );
	}
#endif /* !defined( __BORLANDC__ ) */

	return( 1 );
}

/* Prints the copyright information
 */
void evtxtools_output_copyright_fprint(
      FILE *stream )
{
	if( stream == NULL )
	{
		return;
	}
	fprintf(
	 stream,
	 _( "Copyright (C) 2011-2027, %s.\n" ),
	 _( "Joachim Metz" ) );

	fprintf(
	 stream,
	 _( "This is free software; see the source for copying conditions. There is NO\n"
	    "warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.\n" ) );

	fprintf(
	 stream,
	 _( "Report issues via: %s\n" ),
	 PACKAGE_BUGREPORT );
}

/* Prints the version information
 */
void evtxtools_output_version_fprint(
      FILE *stream,
      const char *program )
{
	if( stream == NULL )
	{
		return;
	}
	if( program == NULL )
	{
		return;
	}
	fprintf(
	 stream,
	 "%s %s\n\n",
	 program,
	 LIBEVTX_VERSION_STRING );
}

/* Prints the detailed version information
 */
void evtxtools_output_version_detailed_fprint(
      FILE *stream,
      const char *program )
{
	if( stream == NULL )
	{
		return;
	}
	if( program == NULL )
	{
		return;
	}
	fprintf(
	 stream,
	 "%s %s (libevtx %s",
	 program,
	 LIBEVTX_VERSION_STRING,
	 LIBEVTX_VERSION_STRING );

	fprintf(
	 stream,
	 ", libuna %s",
	 LIBUNA_VERSION_STRING );

	fprintf(
	 stream,
	 ", libbfio %s",
	 LIBBFIO_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfcache %s",
	 LIBFCACHE_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfdatetime %s",
	 LIBFDATETIME_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfguid %s",
	 LIBFGUID_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfvalue %s",
	 LIBFVALUE_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfwevt %s",
	 LIBFWEVT_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfwnt %s",
	 LIBFWNT_VERSION_STRING );

	fprintf(
	 stream,
	 ", libexe %s",
	 LIBEXE_VERSION_STRING );

	fprintf(
	 stream,
	 ", libregf %s",
	 LIBREGF_VERSION_STRING );

	fprintf(
	 stream,
	 ", libwrc %s",
	 LIBWRC_VERSION_STRING );

	fprintf(
	 stream,
	 ")\n\n" );
}

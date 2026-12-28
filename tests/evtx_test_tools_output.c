/*
 * Tools output functions test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_libcerror.h"
#include "evtx_test_macros.h"
#include "evtx_test_unused.h"

#include "../evtxtools/evtxtools_output.h"

/* Tests the evtxtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = evtxtools_output_initialize(
	          _IONBF,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the evtxtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_output_copyright_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream case
	 */
	evtxtools_output_copyright_fprint( NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	evtxtools_output_copyright_fprint( stream );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the evtxtools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_output_version_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream case
	 */
	evtxtools_output_version_fprint( NULL, NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	evtxtools_output_version_fprint( stream, "test" );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the evtxtools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_output_version_detailed_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream case
	 */
	evtxtools_output_version_detailed_fprint( NULL, NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	evtxtools_output_version_detailed_fprint( stream, "test" );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EVTX_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EVTX_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EVTX_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EVTX_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EVTX_TEST_UNREFERENCED_PARAMETER( argc )
	EVTX_TEST_UNREFERENCED_PARAMETER( argv )

	EVTX_TEST_RUN(
	 "evtxtools_output_initialize",
	 evtx_test_tools_output_initialize );

	EVTX_TEST_RUN(
	 "output_copyright_fprint",
	 evtx_test_tools_output_copyright_fprint );

	EVTX_TEST_RUN(
	 "output_version_fprint",
	 evtx_test_tools_output_version_fprint );

	EVTX_TEST_RUN(
	 "output_version_detailed_fprint",
	 evtx_test_tools_output_version_detailed_fprint );

	/* TODO add tests for evtxtools_output_copyright_fprint
	 */

	/* TODO add tests for evtxtools_output_version_fprint
	 */

	/* TODO add tests for evtxtools_output_version_detailed_fprint
	 */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}


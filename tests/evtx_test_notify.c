/*
 * Library notification functions test program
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
#include <types.h>

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define EVTX_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( EVTX_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef EVTX_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_function_hooks.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_libevtx.h"
#include "evtx_test_macros.h"
#include "evtx_test_unused.h"

/* Tests the libevtx_notify_set_verbose function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_notify_set_verbose(
     void )
{
	/* Test invocation of function only
	 */
	libevtx_notify_set_verbose(
	 0 );

	return( 1 );
}

/* Tests the libevtx_notify_set_stream function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_notify_set_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_notify_set_stream(
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_FUNCTION_HOOKS )

	/* Test error cases
	 */
	result = libevtx_notify_stream_open(
	          "notify_stream.log",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	evtx_test_fclose_attempts_before_fail = 0;

	result = libevtx_notify_set_stream(
	          NULL,
	          &error );

	if( evtx_test_fclose_attempts_before_fail != -1 )
	{
		evtx_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Close the stream left open by the failed close attempt
	 */
	result = libevtx_notify_stream_close(
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_EVTX_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
#if defined( HAVE_EVTX_TEST_FUNCTION_HOOKS )
	evtx_test_fclose_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_notify_stream_open function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_notify_stream_open(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_notify_stream_open(
	          "notify_stream.log",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_notify_stream_open(
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libevtx_notify_stream_close(
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

/* Tests the libevtx_notify_stream_close function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_notify_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_notify_stream_close(
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_FUNCTION_HOOKS )

	/* Test error cases
	 */
	result = libevtx_notify_stream_open(
	          "notify_stream.log",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	evtx_test_fclose_attempts_before_fail = 0;

	result = libevtx_notify_stream_close(
	          &error );

	if( evtx_test_fclose_attempts_before_fail != -1 )
	{
		evtx_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Close the stream left open by the failed close attempt
	 */
	result = libevtx_notify_stream_close(
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_EVTX_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
#if defined( HAVE_EVTX_TEST_FUNCTION_HOOKS )
	evtx_test_fclose_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "libevtx_notify_set_verbose",
	 evtx_test_notify_set_verbose );

	EVTX_TEST_RUN(
	 "libevtx_notify_set_stream",
	 evtx_test_notify_set_stream );

	EVTX_TEST_RUN(
	 "libevtx_notify_stream_open",
	 evtx_test_notify_stream_open );

	EVTX_TEST_RUN(
	 "libevtx_notify_stream_close",
	 evtx_test_notify_stream_close );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

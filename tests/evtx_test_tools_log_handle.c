/*
 * Tools log_handle type test program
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
#include <memory.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_libcerror.h"
#include "evtx_test_macros.h"
#include "evtx_test_memory.h"
#include "evtx_test_unused.h"

#include "../evtxtools/log_handle.h"

/* Tests the log_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_log_handle_initialize(
      void )
{
	libcerror_error_t *error        = NULL;
	log_handle_t *log_handle        = NULL;
	int result                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = log_handle_initialize(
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

	log_handle   = (log_handle_t *) 0x12345678UL;

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	log_handle   = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test log_handle_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = log_handle_initialize(
		          &log_handle,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( log_handle != NULL )
			{
				log_handle_free(
				 &log_handle,
				 NULL );
			}
		}
		else
		{
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "log_handle",
			 log_handle );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test log_handle_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = log_handle_initialize(
		          &log_handle,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( log_handle != NULL )
			{
				log_handle_free(
				 &log_handle,
				 NULL );
			}
		}
		else
		{
			EVTX_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVTX_TEST_ASSERT_IS_NULL(
			 "log_handle",
			 log_handle );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_log_handle_free(
      void )
{
	libcerror_error_t *error    = NULL;
	log_handle_t *log_handle    = NULL;
	int result                  = 0;

	/* Test error cases
	 */
	result = log_handle_free(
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

	/* Test regular cases
	 */
	result = log_handle_free(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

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
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_open function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_log_handle_open(
      void )
{
	libcerror_error_t *error    = NULL;
	log_handle_t *log_handle    = NULL;
	int result                  = 0;

	/* Test error cases
	 */
	result = log_handle_open(
	          NULL,
	          _SYSTEM_STRING( "log_handle_test.log" ),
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

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "non_existing_directory/log_handle_test.log" ),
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

	/* Test regular cases
	 */
	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_close(
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = log_handle_free(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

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
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_close function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_log_handle_close(
      void )
{
	libcerror_error_t *error    = NULL;
	log_handle_t *log_handle    = NULL;
	int result                  = 0;

	/* Test error cases
	 */
	result = log_handle_close(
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

	/* Test regular cases
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_close(
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_close(
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test closing a second time
	 */
	result = log_handle_close(
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = log_handle_free(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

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
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_printf function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_log_handle_printf(
      void )
{
	libcerror_error_t *error    = NULL;
	log_handle_t *log_handle    = NULL;
	int result                  = 0;

	/* Test printing with an invalid log handle
	 */
	log_handle_printf(
	 NULL,
	 "%s",
	 "invalid log handle" );

	/* Test printing with a log handle that is not open
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	log_handle_printf(
	 log_handle,
	 "%s",
	 "log handle that is not open" );

	/* Test printing with a log handle that is open
	 */
	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	log_handle_printf(
	 log_handle,
	 "%s: %" PRIu32 "\n",
	 "log handle printf",
	 (uint32_t) 42 );

	result = log_handle_close(
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = log_handle_free(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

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
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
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
	 "log_handle_initialize",
	 evtx_test_tools_log_handle_initialize );

	EVTX_TEST_RUN(
	 "log_handle_free",
	 evtx_test_tools_log_handle_free );

	EVTX_TEST_RUN(
	 "log_handle_open",
	 evtx_test_tools_log_handle_open );

	EVTX_TEST_RUN(
	 "log_handle_close",
	 evtx_test_tools_log_handle_close );

	EVTX_TEST_RUN(
	 "log_handle_printf",
	 evtx_test_tools_log_handle_printf );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

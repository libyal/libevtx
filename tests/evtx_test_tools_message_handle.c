/*
 * Tools message_handle type test program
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

#include "evtx_test_data.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_macros.h"
#include "evtx_test_memory.h"
#include "evtx_test_unused.h"

#include "../evtxtools/message_handle.h"

/* Tests the message_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = message_handle_initialize(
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

	message_handle = (message_handle_t *) 0x12345678UL;

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	message_handle = NULL;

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
		/* Test message_handle_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_initialize(
		          &message_handle,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( message_handle != NULL )
			{
				message_handle_free(
				 &message_handle,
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
			 "message_handle",
			 message_handle );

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
		/* Test message_handle_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = message_handle_initialize(
		          &message_handle,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( message_handle != NULL )
			{
				message_handle_free(
				 &message_handle,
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
			 "message_handle",
			 message_handle );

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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Writes a synthetic registry file to disk
 * Returns 1 if successful or 0 if not
 */
static int evtx_test_tools_message_handle_write_registry_file(
            const char *filename )
{
	libcerror_error_t *error = NULL;
	uint8_t *file_data        = NULL;
	size_t file_data_size     = 0;
	FILE *file_stream         = NULL;
	size_t fwrite_count        = 0;
	int fclose_result         = 0;
	int result               = 0;

	file_data = evtx_test_data_generate_registry_file(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = fopen(
	               filename,
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite_count = fwrite(
	                file_data,
	                1,
	                file_data_size,
	                file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "fwrite_count",
	 fwrite_count,
	 file_data_size );

	fclose_result = fclose(
	                 file_stream );

	file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "fclose_result",
	 fclose_result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	result = 1;

on_error:
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( result );
}

/* Tests the message_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_ascii_codepage(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_ascii_codepage(
	          NULL,
	          1252,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_ascii_codepage(
	          message_handle,
	          1252,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_preferred_language_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_preferred_language_identifier(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_preferred_language_identifier(
	          NULL,
	          0x00000409UL,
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_preferred_language_identifier(
	          message_handle,
	          0x00000409UL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_software_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_software_registry_filename(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_software_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_system_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_system_registry_filename(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_system_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_registry_directory_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_registry_directory_name(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_registry_directory_name(
	          NULL,
	          _SYSTEM_STRING( "config" ),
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_registry_directory_name(
	          message_handle,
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

	result = message_handle_set_registry_directory_name(
	          message_handle,
	          _SYSTEM_STRING( "config" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_set_resource_files_path function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_set_resource_files_path(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_set_resource_files_path(
	          NULL,
	          _SYSTEM_STRING( "resource_files" ),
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_resource_files_path(
	          message_handle,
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

	result = message_handle_set_resource_files_path(
	          message_handle,
	          _SYSTEM_STRING( "resource_files" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_signal_abort(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_signal_abort(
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_signal_abort(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_close_input function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_close_input(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_close_input(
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message_handle_open_software_registry_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_open_software_registry_file(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_open_software_registry_file(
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

	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "non_existing_registry_file" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 0 );
}

/* Tests the message_handle_open_system_registry_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_open_system_registry_file(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	system_character_t *value_string = NULL;
	size_t value_string_size         = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_open_system_registry_file(
	          NULL,
	          "System",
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

	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "non_existing_registry_file" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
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

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a value by event source
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource1" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestStringValue1" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestStringValue1" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string        = NULL;
	value_string_size   = 0;

	/* Test retrieving a value by event source from the second control set
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource2" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource2" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestStringValue2" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestStringValue2" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string        = NULL;
	value_string_size   = 0;

	/* Test retrieving a value by provider identifier
	 */
	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          system_string_length(
	           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
	          _SYSTEM_STRING( "TestValue" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestProviderValue" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestProviderValue" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string        = NULL;
	value_string_size   = 0;

	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value_string != NULL )
	{
		memory_free(
		 value_string );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 0 );
}

/* Tests the message_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_open_input(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_open_input(
	          NULL,
	          "System",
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

	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_input(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_close_input(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_free(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	remove(
	 "evtx_test_tools_message_handle.hive" );

	return( 0 );
}

/* Tests the message_handle_get_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_resource_file(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file(
	          NULL,
	          NULL,
	          0,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_mui_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_mui_resource_file(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_mui_resource_file(
	          NULL,
	          NULL,
	          0,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_mui_resource_file_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_mui_resource_file_from_cache(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_mui_resource_file_from_cache(
	          NULL,
	          NULL,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_resource_file_by_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_resource_file_by_provider_identifier(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_by_provider_identifier(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_message_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_message_string(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_message_string(
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_message_string_from_resource_file function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_message_string_from_resource_file(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_message_string_from_resource_file(
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_value_by_event_source function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_value_by_event_source(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_value_by_event_source(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_value_by_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_value_by_provider_identifier(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_value_by_provider_identifier(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_resource_file_path function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_resource_file_path(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_path(
	          NULL,
	          NULL,
	          0,
	          NULL,
	          0,
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_get_resource_file_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_get_resource_file_from_cache(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = message_handle_get_resource_file_from_cache(
	          NULL,
	          NULL,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the message_handle_open_input, message_handle_open_software_registry_file
 * and message_handle_open_system_registry_file functions with unset registry filenames
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_open_input_default_filenames(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = message_handle_open_input(
	          NULL,
	          "System",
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

	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening the input with unset registry filenames; the open functions
	 * act as no-ops and report success or unavailability
	 */
	result = message_handle_open_input(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening the registry files with a non-existing registry directory name
	 */
	result = message_handle_set_registry_directory_name(
	          message_handle,
	          _SYSTEM_STRING( "non_existing_registry_directory" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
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

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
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

	result = message_handle_open_input(
	          message_handle,
	          "System",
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

	result = message_handle_free(
	          &message_handle,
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
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the message handle registry value retrieval functions with a synthetic registry file
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_registry_values(
     void )
{
	libcerror_error_t *error         = NULL;
	message_handle_t *message_handle = NULL;
	system_character_t *value_string = NULL;
	size_t value_string_size         = 0;
	int result                       = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 64;
	int test_number                = 0;
#endif

	/* Write the synthetic registry file
	 */
	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle_values.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_values.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_values.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_system_registry_file(
	          message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a value by event source from the first control set
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource1" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestStringValue1" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestStringValue1" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string       = NULL;
	value_string_size  = 0;

	/* Test retrieving a value by event source from the second control set
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "TestEventSource2" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource2" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestStringValue2" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestStringValue2" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string       = NULL;
	value_string_size  = 0;

	/* Test retrieving a value by provider identifier
	 */
	result = message_handle_get_value_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          system_string_length(
	           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
	          _SYSTEM_STRING( "TestValue" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "value_string",
	 value_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     value_string,
	     _SYSTEM_STRING( "TestProviderValue" ),
	     system_string_length(
	      _SYSTEM_STRING( "TestProviderValue" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "value_string",
		 0,
		 1 );
	}
	memory_free(
	 value_string );

	value_string       = NULL;
	value_string_size  = 0;

	/* Test retrieving a value for a non existing event source
	 */
	result = message_handle_get_value_by_event_source(
	          message_handle,
	          _SYSTEM_STRING( "NonExistingEventSource" ),
	          system_string_length(
	           _SYSTEM_STRING( "NonExistingEventSource" ) ),
	          _SYSTEM_STRING( "TestValue1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestValue1" ) ),
	          &value_string,
	          &value_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_value_by_event_source with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_value_by_event_source(
		          message_handle,
		          _SYSTEM_STRING( "TestEventSource1" ),
		          system_string_length(
		           _SYSTEM_STRING( "TestEventSource1" ) ),
		           _SYSTEM_STRING( "TestValue1" ),
		          system_string_length(
		           _SYSTEM_STRING( "TestValue1" ) ),
		           &value_string,
		           &value_string_size,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	if( value_string != NULL )
	{
		memory_free(
		 value_string );

		value_string = NULL;
	}
	value_string_size = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_value_by_provider_identifier with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_value_by_provider_identifier(
		          message_handle,
		          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
		          system_string_length(
		           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
		           _SYSTEM_STRING( "TestValue" ),
		          system_string_length(
		           _SYSTEM_STRING( "TestValue" ) ),
		           &value_string,
		           &value_string_size,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	if( value_string != NULL )
	{
		memory_free(
		 value_string );

		value_string = NULL;
	}
	value_string_size = 0;

	result = message_handle_free(
	          &message_handle,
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
	if( value_string != NULL )
	{
		memory_free(
		 value_string );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
		 &error );
	}
	return( 0 );
}

/* The provider identifier of the synthetic PE resource file manifest
 */
static const uint8_t evtx_test_tools_message_handle_provider_identifier[ 16 ] = {
	0xbc, 0x3b, 0x88, 0x67, 0x92, 0xd5, 0x02, 0x4d,
	0x8e, 0x29, 0x66, 0x90, 0x7f, 0xcb, 0x07, 0xd6
};

/* Tests the message handle resource file functions with a synthetic PE resource file
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_message_handle_resource_files(
     void )
{
	libcerror_error_t *error                      = NULL;
	message_handle_t *message_handle              = NULL;
	message_string_t *message_string              = NULL;
	resource_file_t *resource_file                = NULL;
	resource_file_t *resource_file_from_cache     = NULL;
	resource_file_t *mui_resource_file            = NULL;
	resource_file_t *mui_resource_file_from_cache = NULL;
	resource_file_t *provider_resource_file       = NULL;
	system_character_t *resource_file_path        = NULL;
	const system_character_t *expected_file_path  = NULL;
	uint8_t *pe_file_data                         = NULL;
	FILE *file_stream                             = NULL;
	size_t resource_file_path_size                = 0;
	size_t pe_file_data_size                      = 0;
	size_t fwrite_count                           = 0;
	int fclose_result                             = 0;
	int result                                    = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 64;
	int test_number                = 0;
#endif

	/* Write the synthetic PE resource file
	 */
	pe_file_data = evtx_test_data_generate_pe_file(
	                &pe_file_data_size,
	                &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "pe_file_data",
	 pe_file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = fopen(
	               "evtx_test_tools_message_handle_pe.dll",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite_count = fwrite(
	                pe_file_data,
	                1,
	                pe_file_data_size,
	                file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "fwrite_count",
	 fwrite_count,
	 pe_file_data_size );

	fclose_result = fclose(
	                 file_stream );

	file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "fclose_result",
	 fclose_result,
	 0 );

	memory_free(
	 pe_file_data );

	pe_file_data = NULL;

	/* Write the synthetic registry file
	 */
	result = evtx_test_tools_message_handle_write_registry_file(
	          "evtx_test_tools_message_handle_resources.hive" );

	if( result != 1 )
	{
		goto on_error;
	}
	result = message_handle_initialize(
	          &message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_handle",
	 message_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_software_registry_filename(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_resources.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_software_registry_file(
	          message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the resource file path for a non existing file
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "NonExistingResourceFile.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "NonExistingResourceFile.dll" ) ),
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     resource_file_path,
	     _SYSTEM_STRING( "." ),
	     system_string_length(
	      _SYSTEM_STRING( "." ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "resource_file_path",
		 0,
		 1 );
	}
	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test the resource file path for an existing file
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( WINAPI ) || defined( __MINGW32__ )
	expected_file_path = _SYSTEM_STRING( ".\\evtx_test_tools_message_handle_pe.dll" );
#else
	expected_file_path = _SYSTEM_STRING( "./evtx_test_tools_message_handle_pe.dll" );
#endif
	if( system_string_compare(
	     resource_file_path,
	     expected_file_path,
	     system_string_length(
	      expected_file_path ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "resource_file_path",
		 0,
		 1 );
	}
	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test the resource file path with a %SystemRoot% segment
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "%SystemRoot%\\evtx_test_resource_file.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "%SystemRoot%\\evtx_test_resource_file.dll" ) ),
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test the resource file path with a language string
	 */
	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          _SYSTEM_STRING( "en-US" ),
	          system_string_length(
	           _SYSTEM_STRING( "en-US" ) ),
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test the resource file path with a resource files path
	 */
	result = message_handle_set_resource_files_path(
	          message_handle,
	          _SYSTEM_STRING( ".." ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_get_resource_file_path(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          NULL,
	          0,
	          &resource_file_path,
	          &resource_file_path_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_path",
	 resource_file_path );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     resource_file_path,
	     _SYSTEM_STRING( ".." ),
	     system_string_length(
	      _SYSTEM_STRING( ".." ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "resource_file_path",
		 0,
		 1 );
	}
	memory_free(
	 resource_file_path );

	resource_file_path       = NULL;
	resource_file_path_size  = 0;

	/* Test retrieving a resource file
	 */
	result = message_handle_get_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          &resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file",
	 resource_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a resource file from the cache
	 */
	result = message_handle_get_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          &resource_file_from_cache,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "resource_file_from_cache",
	 resource_file_from_cache );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a message string from a resource file
	 */
	result = message_handle_get_message_string_from_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          (uint32_t) 0x00000001,
	          &message_string,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_string",
	 message_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_compare(
	     message_string->string,
	     _SYSTEM_STRING( "A test value\r\n" ),
	     system_string_length(
	      _SYSTEM_STRING( "A test value\r\n" ) ) ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "message_string->string",
		 0,
		 1 );
	}
	/* Test retrieving a MUI resource file
	 */
	result = message_handle_get_mui_resource_file(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          &mui_resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "mui_resource_file",
	 mui_resource_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a MUI resource file from the cache
	 */
	result = message_handle_get_mui_resource_file_from_cache(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          &mui_resource_file_from_cache,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "mui_resource_file_from_cache",
	 mui_resource_file_from_cache );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving a resource file by provider identifier
	 */
	result = message_handle_get_resource_file_by_provider_identifier(
	          message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
	          system_string_length(
	           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
	          evtx_test_tools_message_handle_provider_identifier,
	          sizeof( evtx_test_tools_message_handle_provider_identifier ),
	          &provider_resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "provider_resource_file",
	 provider_resource_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_resource_file_path with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_resource_file_path(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           NULL,
		           0,
		           &resource_file_path,
		           &resource_file_path_size,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	resource_file                = NULL;
	resource_file_from_cache     = NULL;
	mui_resource_file            = NULL;
	mui_resource_file_from_cache = NULL;
	provider_resource_file       = NULL;
	message_string               = NULL;

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_resource_file with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_resource_file(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		           &resource_file,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_resource_file_from_cache with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_resource_file_from_cache(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           &resource_file_from_cache,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_message_string_from_resource_file with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_message_string_from_resource_file(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           (uint32_t) 0x00000001,
		           &message_string,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_mui_resource_file with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_mui_resource_file(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		           &mui_resource_file,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_mui_resource_file_from_cache with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_mui_resource_file_from_cache(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           &mui_resource_file_from_cache,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test message_handle_get_resource_file_by_provider_identifier with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = message_handle_get_resource_file_by_provider_identifier(
		          message_handle,
		          _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ),
		          system_string_length(
		           _SYSTEM_STRING( "evtx_test_tools_message_handle_pe.dll" ) ),
		           evtx_test_tools_message_handle_provider_identifier,
		           sizeof( evtx_test_tools_message_handle_provider_identifier ),
		           &provider_resource_file,
		           &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;
		}
		if( result != -1 )
		{
			break;
		}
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
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	result = message_handle_free(
	          &message_handle,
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
	if( resource_file_path != NULL )
	{
		memory_free(
		 resource_file_path );
	}
	if( pe_file_data != NULL )
	{
		memory_free(
		 pe_file_data );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_handle != NULL )
	{
		message_handle_free(
		 &message_handle,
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
	 "message_handle_initialize",
	 evtx_test_tools_message_handle_initialize );

	EVTX_TEST_RUN(
	 "message_handle_free",
	 evtx_test_tools_message_handle_free );

	EVTX_TEST_RUN(
	 "message_handle_set_ascii_codepage",
	 evtx_test_tools_message_handle_set_ascii_codepage );

	EVTX_TEST_RUN(
	 "message_handle_set_preferred_language_identifier",
	 evtx_test_tools_message_handle_set_preferred_language_identifier );

	EVTX_TEST_RUN(
	 "message_handle_set_software_registry_filename",
	 evtx_test_tools_message_handle_set_software_registry_filename );

	EVTX_TEST_RUN(
	 "message_handle_set_system_registry_filename",
	 evtx_test_tools_message_handle_set_system_registry_filename );

	EVTX_TEST_RUN(
	 "message_handle_set_registry_directory_name",
	 evtx_test_tools_message_handle_set_registry_directory_name );

	EVTX_TEST_RUN(
	 "message_handle_set_resource_files_path",
	 evtx_test_tools_message_handle_set_resource_files_path );

	EVTX_TEST_RUN(
	 "message_handle_signal_abort",
	 evtx_test_tools_message_handle_signal_abort );

	EVTX_TEST_RUN(
	 "message_handle_close_input",
	 evtx_test_tools_message_handle_close_input );

	EVTX_TEST_RUN(
	 "message_handle_open_software_registry_file",
	 evtx_test_tools_message_handle_open_software_registry_file );

	EVTX_TEST_RUN(
	 "message_handle_open_system_registry_file",
	 evtx_test_tools_message_handle_open_system_registry_file );

	EVTX_TEST_RUN(
	 "message_handle_open_input",
	 evtx_test_tools_message_handle_open_input );

	EVTX_TEST_RUN(
	 "get_resource_file",
	 evtx_test_tools_message_handle_get_resource_file );

	EVTX_TEST_RUN(
	 "get_mui_resource_file",
	 evtx_test_tools_message_handle_get_mui_resource_file );

	EVTX_TEST_RUN(
	 "get_mui_resource_file_from_cache",
	 evtx_test_tools_message_handle_get_mui_resource_file_from_cache );

	EVTX_TEST_RUN(
	 "get_resource_file_by_provider_identifier",
	 evtx_test_tools_message_handle_get_resource_file_by_provider_identifier );

	EVTX_TEST_RUN(
	 "get_message_string",
	 evtx_test_tools_message_handle_get_message_string );

	EVTX_TEST_RUN(
	 "get_message_string_from_resource_file",
	 evtx_test_tools_message_handle_get_message_string_from_resource_file );

	EVTX_TEST_RUN(
	 "get_value_by_event_source",
	 evtx_test_tools_message_handle_get_value_by_event_source );

	EVTX_TEST_RUN(
	 "get_value_by_provider_identifier",
	 evtx_test_tools_message_handle_get_value_by_provider_identifier );

	EVTX_TEST_RUN(
	 "get_resource_file_path",
	 evtx_test_tools_message_handle_get_resource_file_path );

	EVTX_TEST_RUN(
	 "get_resource_file_from_cache",
	 evtx_test_tools_message_handle_get_resource_file_from_cache );

	EVTX_TEST_RUN(
	 "open_input_default_filenames",
	 evtx_test_tools_message_handle_open_input_default_filenames );

	EVTX_TEST_RUN(
	 "message_handle_registry_values",
	 evtx_test_tools_message_handle_registry_values );

	EVTX_TEST_RUN(
	 "message_handle_resource_files",
	 evtx_test_tools_message_handle_resource_files );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}


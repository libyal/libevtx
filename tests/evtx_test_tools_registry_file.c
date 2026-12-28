/*
 * Tools registry_file type test program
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

#include "../evtxtools/registry_file.h"

/* Tests the registry_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	registry_file_t *registry_file  = NULL;
	int result                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = registry_file_initialize(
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

	registry_file = (registry_file_t *) 0x12345678UL;

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	registry_file = NULL;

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
		/* Test registry_file_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = registry_file_initialize(
		          &registry_file,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( registry_file != NULL )
			{
				registry_file_free(
				 &registry_file,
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
			 "registry_file",
			 registry_file );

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
		/* Test registry_file_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = registry_file_initialize(
		          &registry_file,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( registry_file != NULL )
			{
				registry_file_free(
				 &registry_file,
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
			 "registry_file",
			 registry_file );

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
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = registry_file_free(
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

/* Tests the registry_file_open function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_open(
     void )
{
	libcerror_error_t *error           = NULL;
	registry_file_t *registry_file     = NULL;
	uint8_t *file_data                 = NULL;
	size_t file_data_size              = 0;
	FILE *file_stream                  = NULL;
	size_t fwrite_count                 = 0;
	int fclose_result                  = 0;
	int result                         = 0;

	/* Test error cases
	 */
	result = registry_file_open(
	          NULL,
	          _SYSTEM_STRING( "non_existing_registry_file" ),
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

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "non_existing_registry_file" ),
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

	/* Test opening a synthetic registry file
	 */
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
	               "evtx_test_tools_registry_file.hive",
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

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening an already open registry file
	 */
	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file.hive" ),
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

	result = registry_file_close(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening a synthetic registry file with a root key that has a
	 * single sub key
	 */
	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_data = evtx_test_data_generate_registry_file_variant(
	             &file_data_size,
	             &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = fopen(
	               "evtx_test_tools_registry_file_variant.hive",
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

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file_variant.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_registry_file.hive" );

	remove(
	 "evtx_test_tools_registry_file_variant.hive" );

	return( 1 );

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
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	remove(
	 "evtx_test_tools_registry_file.hive" );

	remove(
	 "evtx_test_tools_registry_file_variant.hive" );

	return( 0 );
}

/* Tests the registry_file_close function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = registry_file_close(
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

/* Tests the registry_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_signal_abort(
     void )
{
	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_signal_abort(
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

	/* Test signaling abort on a not open registry file
	 */
	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_signal_abort(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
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
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_set_ascii_codepage(
     void )
{
	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_set_ascii_codepage(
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

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_set_ascii_codepage(
	          registry_file,
	          99999,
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

	result = registry_file_set_ascii_codepage(
	          registry_file,
	          1252,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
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
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_get_key_by_path function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_registry_file_get_key_by_path(
     void )
{
	libcerror_error_t *error           = NULL;
	libregf_key_t *key                 = NULL;
	registry_file_t *registry_file     = NULL;
	uint8_t *file_data                 = NULL;
	size_t file_data_size              = 0;
	FILE *file_stream                  = NULL;
	size_t fwrite_count                 = 0;
	size_t key_path_length             = 0;
	int fclose_result                  = 0;
	int result                         = 0;

	/* Test error cases
	 */
	result = registry_file_get_key_by_path(
	          NULL,
	          _SYSTEM_STRING( "ControlSet001" ),
	          13,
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

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "ControlSet001" ),
	          13,
	          &key,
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

	/* Test retrieving keys by path from a synthetic registry file
	 */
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
	               "evtx_test_tools_registry_file.hive",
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

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "evtx_test_tools_registry_file.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	key_path_length = system_string_length(
	                   _SYSTEM_STRING( "ControlSet001" ) );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "ControlSet001" ),
	          key_path_length,
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "key",
	 key );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_key_free(
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	key_path_length = system_string_length(
	                   _SYSTEM_STRING( "Microsoft\\Windows NT\\CurrentVersion" ) );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "Microsoft\\Windows NT\\CurrentVersion" ),
	          key_path_length,
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "key",
	 key );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_key_free(
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	key_path_length = system_string_length(
	                   _SYSTEM_STRING( "NonExistentKeyPath" ) );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "NonExistentKeyPath" ),
	          key_path_length,
	          &key,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remove(
	 "evtx_test_tools_registry_file.hive" );

	return( 1 );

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
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	remove(
	 "evtx_test_tools_registry_file.hive" );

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
	 "registry_file_initialize",
	 evtx_test_tools_registry_file_initialize );

	EVTX_TEST_RUN(
	 "registry_file_free",
	 evtx_test_tools_registry_file_free );

	EVTX_TEST_RUN(
	 "registry_file_open",
	 evtx_test_tools_registry_file_open );

	EVTX_TEST_RUN(
	 "registry_file_close",
	 evtx_test_tools_registry_file_close );

	EVTX_TEST_RUN(
	 "registry_file_signal_abort",
	 evtx_test_tools_registry_file_signal_abort );

	EVTX_TEST_RUN(
	 "registry_file_set_ascii_codepage",
	 evtx_test_tools_registry_file_set_ascii_codepage );

	EVTX_TEST_RUN(
	 "registry_file_get_key_by_path",
	 evtx_test_tools_registry_file_get_key_by_path );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}


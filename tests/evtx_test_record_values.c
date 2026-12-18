/*
 * Library record_values type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_data.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_libevtx.h"
#include "evtx_test_macros.h"
#include "evtx_test_memory.h"
#include "evtx_test_unused.h"

#include "../libevtx/libevtx_definitions.h"
#include "../libevtx/libevtx_io_handle.h"
#include "../libevtx/libevtx_record_values.h"
#include "../libevtx/libevtx_template_definition.h"

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

/* Resets cached XML value pointers on a record values instance so subsequent
 * getters exercise cold XML lookups
 */
void evtx_test_record_values_reset_cached_values(
      libevtx_record_values_t *record_values )
{
	if( record_values != NULL )
	{
		record_values->provider_xml_tag               = NULL;
		record_values->provider_identifier_value      = NULL;
		record_values->provider_name_value            = NULL;
		record_values->version_value                  = NULL;
		record_values->event_identifier_xml_tag       = NULL;
		record_values->time_created_value             = NULL;
		record_values->level_value                    = NULL;
		record_values->channel_value                  = NULL;
		record_values->computer_value                 = NULL;
		record_values->user_security_identifier_value = NULL;
		record_values->binary_data_value              = NULL;
	}
}

/* Creates and opens a synthetic source record values
 * Returns 1 if successful or -1 on error
 */
int evtx_test_record_values_open_source(
     int mode,
     uint8_t **chunk_data,
     libevtx_io_handle_t **io_handle,
     libevtx_record_values_t **record_values,
     libcerror_error_t **error )
{
	libevtx_io_handle_t *safe_io_handle         = NULL;
	libevtx_record_values_t *safe_record_values = NULL;
	uint8_t *safe_chunk_data                    = NULL;
	static char *function                       = "evtx_test_record_values_open_source";
	size_t record_size                          = 0;

	if( chunk_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid chunk data.",
		 function );

		return( -1 );
	}
	if( io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid IO handle.",
		 function );

		return( -1 );
	}
	if( record_values == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid record values.",
		 function );

		return( -1 );
	}
	safe_chunk_data = (uint8_t *) memory_allocate(
	                               8192 );

	if( safe_chunk_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create chunk data.",
		 function );

		goto on_error;
	}
	if( memory_set(
	     safe_chunk_data,
	     0,
	     8192 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear chunk data.",
		 function );

		goto on_error;
	}
	if( evtx_test_data_build_record(
	     safe_chunk_data,
	     8192,
	     512,
	     100,
	     (uint64_t) 0x019db1ded53e8000ULL,
	     mode,
	     &record_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to build record data.",
		 function );

		goto on_error;
	}
	if( libevtx_io_handle_initialize(
	     &safe_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize IO handle.",
		 function );

		goto on_error;
	}
	if( libevtx_record_values_initialize(
	     &safe_record_values,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize record values.",
		 function );

		goto on_error;
	}
	if( libevtx_record_values_read_header(
	     safe_record_values,
	     safe_io_handle,
	     safe_chunk_data,
	     8192,
	     512,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_READ_FAILED,
		 "%s: unable to read record values header.",
		 function );

		goto on_error;
	}
	if( libevtx_record_values_read_xml_document(
	     safe_record_values,
	     safe_io_handle,
	     safe_chunk_data,
	     8192,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_READ_FAILED,
		 "%s: unable to read record values XML document.",
		 function );

		goto on_error;
	}
	*chunk_data    = safe_chunk_data;
	*io_handle     = safe_io_handle;
	*record_values = safe_record_values;

	return( 1 );

on_error:
	if( safe_record_values != NULL )
	{
		libevtx_record_values_free(
		 &safe_record_values,
		 NULL );
	}
	if( safe_io_handle != NULL )
	{
		libevtx_io_handle_free(
		 &safe_io_handle,
		 NULL );
	}
	if( safe_chunk_data != NULL )
	{
		memory_free(
		 safe_chunk_data );
	}
	return( -1 );
}

/* Closes and frees a synthetic source record values
 * Returns 0 if successful or -1 on error
 */
int evtx_test_record_values_close_source(
     uint8_t **chunk_data,
     libevtx_io_handle_t **io_handle,
     libevtx_record_values_t **record_values,
     libcerror_error_t **error )
{
	static char *function = "evtx_test_record_values_close_source";
	int result            = 0;

	if( chunk_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid chunk data.",
		 function );

		return( -1 );
	}
	if( io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid IO handle.",
		 function );

		return( -1 );
	}
	if( record_values == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid record values.",
		 function );

		return( -1 );
	}
	if( *record_values != NULL )
	{
		if( libevtx_record_values_free(
		     record_values,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
			 "%s: unable to free record values.",
			 function );

			result = -1;
		}
	}
	if( *io_handle != NULL )
	{
		if( libevtx_io_handle_free(
		     io_handle,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
			 "%s: unable to free IO handle.",
			 function );

			result = -1;
		}
	}
	if( *chunk_data != NULL )
	{
		memory_free(
		 *chunk_data );

		*chunk_data = NULL;
	}
	return( result );
}

/* Tests the libevtx_record_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_initialize(
     void )
{
	libcerror_error_t *error               = NULL;
	libevtx_record_values_t *record_values = NULL;
	int result                             = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 1;
	int number_of_memset_fail_tests        = 1;
	int test_number                        = 0;
#endif

	/* Test regular cases
	 */
	result = libevtx_record_values_initialize(
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_free(
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_initialize(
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

	record_values = (libevtx_record_values_t *) 0x12345678UL;

	result = libevtx_record_values_initialize(
	          &record_values,
	          &error );

	record_values = NULL;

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
		/* Test libevtx_record_values_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = libevtx_record_values_initialize(
		          &record_values,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( record_values != NULL )
			{
				libevtx_record_values_free(
				 &record_values,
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
			 "record_values",
			 record_values );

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
		/* Test libevtx_record_values_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = libevtx_record_values_initialize(
		          &record_values,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( record_values != NULL )
			{
				libevtx_record_values_free(
				 &record_values,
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
			 "record_values",
			 record_values );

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
	if( record_values != NULL )
	{
		libevtx_record_values_free(
		 &record_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevtx_record_values_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevtx_record_values_free(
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

/* Tests the libevtx_record_values_clone function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_clone(
     void )
{
	libcerror_error_t *error                           = NULL;
	libevtx_record_values_t *destination_record_values = NULL;
	libevtx_record_values_t *source_record_values      = NULL;
	int result                                         = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests                    = 1;
	int test_number                                    = 0;
#endif

	/* Initialize test
	 */
	result = libevtx_record_values_initialize(
	          &source_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "source_record_values",
	 source_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevtx_record_values_clone(
	          &destination_record_values,
	          source_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "destination_record_values",
	 destination_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_free(
	          &destination_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "destination_record_values",
	 destination_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_clone(
	          &destination_record_values,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "destination_record_values",
	 destination_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_clone(
	          NULL,
	          source_record_values,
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

	destination_record_values = (libevtx_record_values_t *) 0x12345678UL;

	result = libevtx_record_values_clone(
	          &destination_record_values,
	          source_record_values,
	          &error );

	destination_record_values = NULL;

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
		/* Test libevtx_record_values_clone with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = libevtx_record_values_clone(
		          &destination_record_values,
		          source_record_values,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( destination_record_values != NULL )
			{
				libevtx_record_values_free(
				 &destination_record_values,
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
			 "destination_record_values",
			 destination_record_values );

			EVTX_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EVTX_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libevtx_record_values_free(
	          &source_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "source_record_values",
	 source_record_values );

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
	if( destination_record_values != NULL )
	{
		libevtx_record_values_free(
		 &destination_record_values,
		 NULL );
	}
	if( source_record_values != NULL )
	{
		libevtx_record_values_free(
		 &source_record_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevtx_record_values_read_header function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_read_header(
     void )
{
	libcerror_error_t *error               = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_values_t *record_values = NULL;
	uint8_t *chunk_data                    = NULL;
	void *memset_result                    = NULL;
	size_t record_size                     = 0;
	int result                             = 0;

	/* Initialize test
	 */
	chunk_data = (uint8_t *) memory_allocate(
	                          4096 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_data",
	 chunk_data );

	memset_result = memory_set(
	                 chunk_data,
	                 0,
	                 4096 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libevtx_io_handle_initialize(
	          &io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_initialize(
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          512,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_read_header(
	          NULL,
	          io_handle,
	          chunk_data,
	          4096,
	          512,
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

	result = libevtx_record_values_read_header(
	          record_values,
	          NULL,
	          chunk_data,
	          4096,
	          512,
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

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          NULL,
	          4096,
	          512,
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

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          (size_t) SSIZE_MAX + 1,
	          512,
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

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          4096,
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

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          4080,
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

	/* Test error case where signature is invalid
	 */
	chunk_data[ 512 ] = 0x99;

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          512,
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

	/* Test error cases where record size or size copy is invalid
	 */
	result = evtx_test_data_build_record(
	          chunk_data,
	          4096,
	          512,
	          1,
	          (uint64_t) 0x019db1ded53e8000ULL,
	          EVTX_TEST_RECORD_MODE_MINIMAL,
	          &record_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_data[ 516 ] ),
	 8 );

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          512,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_data[ 516 ] ),
	 (uint32_t) record_size );

	chunk_data[ 512 + record_size - 4 ] ^= 0xff;

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          512,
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

	/* Test regular case with valid record header
	 */
	chunk_data[ 512 + record_size - 4 ] ^= 0xff;

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          512,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libevtx_record_values_free(
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_io_handle_free(
	          &io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 chunk_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record_values != NULL )
	{
		libevtx_record_values_free(
		 &record_values,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libevtx_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( chunk_data != NULL )
	{
		memory_free(
		 chunk_data );
	}
	return( 0 );
}

/* Tests the libevtx_record_values_read_xml_document function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_read_xml_document(
     void )
{
	libcerror_error_t *error               = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_values_t *record_values = NULL;
	uint8_t *chunk_data                    = NULL;
	void *memset_result                    = NULL;
	size_t record_size                     = 0;
	int result                             = 0;

	/* Initialize test
	 */
	chunk_data = (uint8_t *) memory_allocate(
	                          4096 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_data",
	 chunk_data );

	memset_result = memory_set(
	                 chunk_data,
	                 0,
	                 4096 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = evtx_test_data_build_record(
	          chunk_data,
	          4096,
	          512,
	          1,
	          (uint64_t) 0x019db1ded53e8000ULL,
	          EVTX_TEST_RECORD_MODE_MINIMAL,
	          &record_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_io_handle_initialize(
	          &io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_initialize(
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_read_header(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          512,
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
	result = libevtx_record_values_read_xml_document(
	          NULL,
	          io_handle,
	          chunk_data,
	          4096,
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

	result = libevtx_record_values_read_xml_document(
	          record_values,
	          NULL,
	          chunk_data,
	          4096,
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

	result = libevtx_record_values_read_xml_document(
	          record_values,
	          io_handle,
	          NULL,
	          4096,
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

	result = libevtx_record_values_read_xml_document(
	          record_values,
	          io_handle,
	          chunk_data,
	          (size_t) SSIZE_MAX + 1,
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

	result = libevtx_record_values_read_xml_document(
	          record_values,
	          io_handle,
	          chunk_data,
	          500,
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

	result = libevtx_record_values_read_xml_document(
	          record_values,
	          io_handle,
	          chunk_data,
	          530,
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

	result = libevtx_record_values_read_xml_document(
	          record_values,
	          io_handle,
	          chunk_data,
	          512 + record_size - 16,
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

	/* Test error case where XML document data is invalid
	 */
	chunk_data[ 512 + 24 ] = 0xff;

	result = libevtx_record_values_read_xml_document(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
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
	chunk_data[ 512 + 24 ] = 0x0f;

	result = libevtx_record_values_read_xml_document(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where XML document is already set
	 */
	result = libevtx_record_values_read_xml_document(
	          record_values,
	          io_handle,
	          chunk_data,
	          4096,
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
	result = libevtx_record_values_free(
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_io_handle_free(
	          &io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 chunk_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record_values != NULL )
	{
		libevtx_record_values_free(
		 &record_values,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libevtx_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( chunk_data != NULL )
	{
		memory_free(
		 chunk_data );
	}
	return( 0 );
}

/* Tests the libevtx_record_values_get_event_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_event_identifier(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error  = NULL;
	uint32_t event_identifier = 0;
	int pass                  = 0;
	int result                = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_event_identifier(
		          record_values,
		          &event_identifier,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_EQUAL_UINT32(
		 "event_identifier",
		 event_identifier,
		 1000 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_event_identifier(
	          NULL,
	          &event_identifier,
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

	result = libevtx_record_values_get_event_identifier(
	          empty_record_values,
	          &event_identifier,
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

	result = libevtx_record_values_get_event_identifier(
	          record_values,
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

/* Tests the libevtx_record_values_get_event_identifier_qualifiers function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_event_identifier_qualifiers(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error                       = NULL;
	libevtx_io_handle_t *utf16_io_handle           = NULL;
	libevtx_record_values_t *utf16_record_values   = NULL;
	uint8_t *utf16_chunk_data                      = NULL;
	uint32_t event_identifier_qualifiers           = 0;
	int pass                                       = 0;
	int result                                     = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_event_identifier_qualifiers(
		          record_values,
		          &event_identifier_qualifiers,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_EQUAL_UINT32(
		 "event_identifier_qualifiers",
		 event_identifier_qualifiers,
		 16384 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_event_identifier_qualifiers(
	          minimal_record_values,
	          &event_identifier_qualifiers,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test UTF-16 string Qualifiers attribute
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS,
	          &utf16_chunk_data,
	          &utf16_io_handle,
	          &utf16_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "utf16_record_values",
	 utf16_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_event_identifier_qualifiers(
	          utf16_record_values,
	          &event_identifier_qualifiers,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "event_identifier_qualifiers",
	 event_identifier_qualifiers,
	 5 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &utf16_chunk_data,
	          &utf16_io_handle,
	          &utf16_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "utf16_record_values",
	 utf16_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test non-NUL-terminated 2-byte UTF-16 string Qualifiers attribute
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS_UNTERMINATED,
	          &utf16_chunk_data,
	          &utf16_io_handle,
	          &utf16_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "utf16_record_values",
	 utf16_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_event_identifier_qualifiers(
	          utf16_record_values,
	          &event_identifier_qualifiers,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "event_identifier_qualifiers",
	 event_identifier_qualifiers,
	 5 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &utf16_chunk_data,
	          &utf16_io_handle,
	          &utf16_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "utf16_record_values",
	 utf16_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_event_identifier_qualifiers(
	          NULL,
	          &event_identifier_qualifiers,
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

	result = libevtx_record_values_get_event_identifier_qualifiers(
	          empty_record_values,
	          &event_identifier_qualifiers,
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

	result = libevtx_record_values_get_event_identifier_qualifiers(
	          record_values,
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
	evtx_test_record_values_close_source(
	 &utf16_chunk_data,
	 &utf16_io_handle,
	 &utf16_record_values,
	 NULL );

	return( 0 );
}

/* Tests the libevtx_record_values_get_event_version function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_event_version(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	uint8_t event_version    = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_event_version(
		          record_values,
		          &event_version,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_EQUAL_UINT8(
		 "event_version",
		 event_version,
		 2 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_event_version(
	          minimal_record_values,
	          &event_version,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_event_version(
	          NULL,
	          &event_version,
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

	result = libevtx_record_values_get_event_version(
	          empty_record_values,
	          &event_version,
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

	result = libevtx_record_values_get_event_version(
	          record_values,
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

/* Tests the libevtx_record_values_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_creation_time(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	uint64_t creation_time   = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_creation_time(
		          record_values,
		          &creation_time,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_EQUAL_UINT64(
		 "creation_time",
		 creation_time,
		 (uint64_t) 0x019db1ded53e8000ULL );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_creation_time(
	          minimal_record_values,
	          &creation_time,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_creation_time(
	          NULL,
	          &creation_time,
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

	result = libevtx_record_values_get_creation_time(
	          empty_record_values,
	          &creation_time,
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

	result = libevtx_record_values_get_creation_time(
	          record_values,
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

/* Tests the libevtx_record_values_get_written_time function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_written_time(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	uint64_t written_time    = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_written_time(
		          record_values,
		          &written_time,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_EQUAL_UINT64(
		 "written_time",
		 written_time,
		 (uint64_t) 0x019db1ded53e8000ULL );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_written_time(
	          NULL,
	          &written_time,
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

	result = libevtx_record_values_get_written_time(
	          empty_record_values,
	          &written_time,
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

	result = libevtx_record_values_get_written_time(
	          record_values,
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

/* Tests the libevtx_record_values_get_event_level function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_event_level(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	uint8_t event_level      = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_event_level(
		          record_values,
		          &event_level,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_EQUAL_UINT8(
		 "event_level",
		 event_level,
		 4 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_event_level(
	          NULL,
	          &event_level,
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

	result = libevtx_record_values_get_event_level(
	          empty_record_values,
	          &event_level,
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

	result = libevtx_record_values_get_event_level(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf8_source_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_source_name_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_source_name_size(
		          record_values,
		          &utf8_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_source_name_size(
	          minimal_record_values,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_source_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_source_name_size(
	          empty_record_values,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_source_name_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf8_source_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_source_name(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_source_name(
		          record_values,
		          utf8_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_source_name(
	          minimal_record_values,
	          utf8_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_source_name(
	          NULL,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_source_name(
	          empty_record_values,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_source_name(
	          record_values,
	          utf8_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf16_source_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_source_name_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_source_name_size(
		          record_values,
		          &utf16_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_source_name_size(
	          minimal_record_values,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_source_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_source_name_size(
	          empty_record_values,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_source_name_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf16_source_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_source_name(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_source_name(
		          record_values,
		          utf16_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_source_name(
	          minimal_record_values,
	          utf16_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_source_name(
	          NULL,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_source_name(
	          empty_record_values,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_source_name(
	          record_values,
	          utf16_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf8_provider_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_provider_identifier_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_provider_identifier_size(
		          record_values,
		          &utf8_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_provider_identifier_size(
	          minimal_record_values,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_provider_identifier_size(
	          NULL,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_provider_identifier_size(
	          empty_record_values,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_provider_identifier_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf8_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_provider_identifier(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_provider_identifier(
		          record_values,
		          utf8_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_provider_identifier(
	          minimal_record_values,
	          utf8_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_provider_identifier(
	          NULL,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_provider_identifier(
	          empty_record_values,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_provider_identifier(
	          record_values,
	          utf8_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf16_provider_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_provider_identifier_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_provider_identifier_size(
		          record_values,
		          &utf16_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_provider_identifier_size(
	          minimal_record_values,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_provider_identifier_size(
	          NULL,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_provider_identifier_size(
	          empty_record_values,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_provider_identifier_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf16_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_provider_identifier(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_provider_identifier(
		          record_values,
		          utf16_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_provider_identifier(
	          minimal_record_values,
	          utf16_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_provider_identifier(
	          NULL,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_provider_identifier(
	          empty_record_values,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_provider_identifier(
	          record_values,
	          utf16_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf8_channel_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_channel_name_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_channel_name_size(
		          record_values,
		          &utf8_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_channel_name_size(
	          minimal_record_values,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_channel_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_channel_name_size(
	          empty_record_values,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_channel_name_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf8_channel_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_channel_name(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_channel_name(
		          record_values,
		          utf8_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_channel_name(
	          minimal_record_values,
	          utf8_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_channel_name(
	          NULL,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_channel_name(
	          empty_record_values,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_channel_name(
	          record_values,
	          utf8_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf16_channel_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_channel_name_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_channel_name_size(
		          record_values,
		          &utf16_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_channel_name_size(
	          minimal_record_values,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_channel_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_channel_name_size(
	          empty_record_values,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_channel_name_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf16_channel_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_channel_name(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_channel_name(
		          record_values,
		          utf16_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_channel_name(
	          minimal_record_values,
	          utf16_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_channel_name(
	          NULL,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_channel_name(
	          empty_record_values,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_channel_name(
	          record_values,
	          utf16_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf8_computer_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_computer_name_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_computer_name_size(
		          record_values,
		          &utf8_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_computer_name_size(
	          minimal_record_values,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_computer_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_computer_name_size(
	          empty_record_values,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_computer_name_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf8_computer_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_computer_name(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_computer_name(
		          record_values,
		          utf8_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_computer_name(
	          minimal_record_values,
	          utf8_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_computer_name(
	          NULL,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_computer_name(
	          empty_record_values,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_computer_name(
	          record_values,
	          utf8_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf16_computer_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_computer_name_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_computer_name_size(
		          record_values,
		          &utf16_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_computer_name_size(
	          minimal_record_values,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_computer_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_computer_name_size(
	          empty_record_values,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_computer_name_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf16_computer_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_computer_name(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_computer_name(
		          record_values,
		          utf16_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_computer_name(
	          minimal_record_values,
	          utf16_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_computer_name(
	          NULL,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_computer_name(
	          empty_record_values,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_computer_name(
	          record_values,
	          utf16_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf8_user_security_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_user_security_identifier_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_user_security_identifier_size(
		          record_values,
		          &utf8_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_user_security_identifier_size(
	          minimal_record_values,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_user_security_identifier_size(
	          NULL,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_user_security_identifier_size(
	          empty_record_values,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_user_security_identifier_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf8_user_security_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_user_security_identifier(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_user_security_identifier(
		          record_values,
		          utf8_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf8_user_security_identifier(
	          minimal_record_values,
	          utf8_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_user_security_identifier(
	          NULL,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_user_security_identifier(
	          empty_record_values,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_user_security_identifier(
	          record_values,
	          utf8_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf16_user_security_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_user_security_identifier_size(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_user_security_identifier_size(
		          record_values,
		          &utf16_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_user_security_identifier_size(
	          minimal_record_values,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_user_security_identifier_size(
	          NULL,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_user_security_identifier_size(
	          empty_record_values,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_user_security_identifier_size(
	          record_values,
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

/* Tests the libevtx_record_values_get_utf16_user_security_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_user_security_identifier(
     libevtx_record_values_t *record_values,
     libevtx_record_values_t *minimal_record_values,
     libevtx_record_values_t *empty_record_values )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_user_security_identifier(
		          record_values,
		          utf16_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_utf16_user_security_identifier(
	          minimal_record_values,
	          utf16_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_user_security_identifier(
	          NULL,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_user_security_identifier(
	          empty_record_values,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_user_security_identifier(
	          record_values,
	          utf16_string,
	          1,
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

/* Tests the libevtx_record_values_get_number_of_strings function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_number_of_strings(
     libevtx_record_values_t *record_values,
     libevtx_io_handle_t *io_handle,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error                        = NULL;
	libevtx_io_handle_t *variant_io_handle          = NULL;
	libevtx_record_values_t *variant_record_values  = NULL;
	uint8_t *variant_chunk_data                     = NULL;
	int number_of_strings                           = 0;
	int pass                                        = 0;
	int result                                      = 0;

	/* Test regular cases (cold lookup and cached lookup)
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_number_of_strings(
		          record_values,
		          io_handle,
		          &number_of_strings,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_strings",
		 number_of_strings,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test UserData record
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_USER_DATA,
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "variant_record_values",
	 variant_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_number_of_strings(
	          variant_record_values,
	          variant_io_handle,
	          &number_of_strings,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "number_of_strings",
	 number_of_strings,
	 2 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "variant_record_values",
	 variant_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test ProcessingErrorData record
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_PROCESSING_ERROR,
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "variant_record_values",
	 variant_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_number_of_strings(
	          variant_record_values,
	          variant_io_handle,
	          &number_of_strings,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "number_of_strings",
	 number_of_strings,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "variant_record_values",
	 variant_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_number_of_strings(
	          NULL,
	          io_handle,
	          &number_of_strings,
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

	result = libevtx_record_values_get_number_of_strings(
	          empty_record_values,
	          io_handle,
	          &number_of_strings,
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

	result = libevtx_record_values_get_number_of_strings(
	          record_values,
	          io_handle,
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
	evtx_test_record_values_close_source(
	 &variant_chunk_data,
	 &variant_io_handle,
	 &variant_record_values,
	 NULL );

	return( 0 );
}

/* Tests the libevtx_record_values_get_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_string_size(
     libevtx_record_values_t *record_values,
     libevtx_io_handle_t *io_handle,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_string_size(
		          record_values,
		          io_handle,
		          0,
		          &utf8_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_string_size(
	          NULL,
	          io_handle,
	          0,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_string_size(
	          empty_record_values,
	          io_handle,
	          0,
	          &utf8_string_size,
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

	result = libevtx_record_values_get_utf8_string_size(
	          record_values,
	          io_handle,
	          99,
	          &utf8_string_size,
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

/* Tests the libevtx_record_values_get_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_string(
     libevtx_record_values_t *record_values,
     libevtx_io_handle_t *io_handle,
     libevtx_record_values_t *empty_record_values )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_string(
		          record_values,
		          io_handle,
		          0,
		          utf8_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_string(
	          NULL,
	          io_handle,
	          0,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_string(
	          empty_record_values,
	          io_handle,
	          0,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_string(
	          record_values,
	          io_handle,
	          0,
	          utf8_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_string_size(
     libevtx_record_values_t *record_values,
     libevtx_io_handle_t *io_handle,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_string_size(
		          record_values,
		          io_handle,
		          1,
		          &utf16_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_string_size(
	          NULL,
	          io_handle,
	          0,
	          &utf16_string_size,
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

	result = libevtx_record_values_get_utf16_string_size(
	          empty_record_values,
	          io_handle,
	          0,
	          &utf16_string_size,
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

/* Tests the libevtx_record_values_get_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_string(
     libevtx_record_values_t *record_values,
     libevtx_io_handle_t *io_handle,
     libevtx_record_values_t *empty_record_values )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_string(
		          record_values,
		          io_handle,
		          1,
		          utf16_string,
		          64,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_string(
	          NULL,
	          io_handle,
	          0,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_string(
	          empty_record_values,
	          io_handle,
	          0,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_string(
	          record_values,
	          io_handle,
	          0,
	          utf16_string,
	          1,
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

/* Tests the libevtx_record_values_parse_data function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_parse_data(
     libevtx_record_values_t *record_values,
     libevtx_io_handle_t *io_handle,
     libevtx_record_values_t *minimal_record_values,
     libevtx_io_handle_t *minimal_io_handle )
{
	libcerror_error_t *error                                  = NULL;
	libevtx_internal_template_definition_t *internal_template = NULL;
	libevtx_io_handle_t *variant_io_handle                    = NULL;
	libevtx_record_values_t *variant_record_values            = NULL;
	libevtx_template_definition_t *template_definition        = NULL;
	uint8_t *variant_chunk_data                               = NULL;
	int number_of_strings                                     = 0;
	int result                                                = 0;

	/* Test regular cases
	 */
	result = libevtx_record_values_parse_data(
	          minimal_record_values,
	          minimal_io_handle,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test parse_data with matching template definition (lazy read)
	 */
	result = libevtx_template_definition_initialize(
	          &template_definition,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "template_definition",
	 template_definition );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_template_definition_set_data(
	          template_definition,
	          evtx_test_template_definition_data1,
	          sizeof( evtx_test_template_definition_data1 ),
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_template = (libevtx_internal_template_definition_t *) template_definition;

	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_TEMPLATE_MATCH,
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_parse_data(
	          variant_record_values,
	          variant_io_handle,
	          internal_template,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_number_of_strings(
	          variant_record_values,
	          variant_io_handle,
	          &number_of_strings,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "number_of_strings",
	 number_of_strings,
	 2 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test parse_data with mismatching template (different element count)
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_FULL,
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevtx_record_values_parse_data(
	          variant_record_values,
	          variant_io_handle,
	          internal_template,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test parse_data with mismatching template (different name size)
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_PROCESSING_ERROR,
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevtx_record_values_parse_data(
	          variant_record_values,
	          variant_io_handle,
	          internal_template,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libevtx_template_definition_free(
	          &template_definition,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case where strings count exceeds LIBEVTX_MAXIMUM_NUMBER_OF_STRINGS
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_EXCESSIVE_STRINGS,
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_parse_data(
	          variant_record_values,
	          variant_io_handle,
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

	result = evtx_test_record_values_close_source(
	          &variant_chunk_data,
	          &variant_io_handle,
	          &variant_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test libevtx_record_values_parse_data_xml_tag_by_template error cases
	 */
	result = libevtx_record_values_parse_data_xml_tag_by_template(
	          NULL,
	          NULL,
	          NULL,
	          0,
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

	result = libevtx_record_values_parse_data_xml_tag_by_template(
	          record_values,
	          NULL,
	          NULL,
	          -1,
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

	result = libevtx_record_values_parse_data_xml_tag_by_template(
	          record_values,
	          NULL,
	          NULL,
	          LIBEVTX_MAXIMUM_RECURSION_DEPTH + 1,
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

	/* Test error cases
	 */
	result = libevtx_record_values_parse_data(
	          NULL,
	          io_handle,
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

	/* Test error case where data was already parsed
	 */
	result = libevtx_record_values_parse_data(
	          record_values,
	          io_handle,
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
	if( template_definition != NULL )
	{
		libevtx_template_definition_free(
		 &template_definition,
		 NULL );
	}
	evtx_test_record_values_close_source(
	 &variant_chunk_data,
	 &variant_io_handle,
	 &variant_record_values,
	 NULL );

	return( 0 );
}

/* Tests the libevtx_record_values_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_data_size(
     libevtx_record_values_t *record_values,
     libevtx_io_handle_t *io_handle,
     libevtx_record_values_t *minimal_record_values,
     libevtx_io_handle_t *minimal_io_handle,
     libevtx_record_values_t *empty_record_values )
{
	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_data_size(
		          record_values,
		          io_handle,
		          &data_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_EQUAL_SIZE(
		 "data_size",
		 data_size,
		 (size_t) 4 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_data_size(
	          minimal_record_values,
	          minimal_io_handle,
	          &data_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_data_size(
	          NULL,
	          io_handle,
	          &data_size,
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

	result = libevtx_record_values_get_data_size(
	          empty_record_values,
	          io_handle,
	          &data_size,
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

/* Tests the libevtx_record_values_get_data function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_data(
     libevtx_record_values_t *record_values,
     libevtx_io_handle_t *io_handle,
     libevtx_record_values_t *minimal_record_values,
     libevtx_io_handle_t *minimal_io_handle,
     libevtx_record_values_t *empty_record_values )
{
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_data(
		          record_values,
		          io_handle,
		          data,
		          4,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libevtx_record_values_get_data(
	          minimal_record_values,
	          minimal_io_handle,
	          data,
	          4,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_values_get_data(
	          NULL,
	          io_handle,
	          data,
	          4,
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

	result = libevtx_record_values_get_data(
	          empty_record_values,
	          io_handle,
	          data,
	          4,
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

	result = libevtx_record_values_get_data(
	          record_values,
	          io_handle,
	          data,
	          1,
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

/* Tests the libevtx_record_values_get_utf8_xml_string_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_xml_string_size(
     libevtx_record_values_t *record_values )
{
	libcerror_error_t *error                         = NULL;
	libevtx_io_handle_t *invalid_sid_io_handle       = NULL;
	libevtx_record_values_t *invalid_sid_record_vals = NULL;
	uint8_t *invalid_sid_chunk_data                  = NULL;
	size_t utf8_string_size                          = 0;
	int pass                                         = 0;
	int result                                       = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_xml_string_size(
		          record_values,
		          &utf8_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_xml_string_size(
	          NULL,
	          &utf8_string_size,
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

	/* Test error case with invalid security identifier
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_INVALID_SECURITY_IDENTIFIER,
	          &invalid_sid_chunk_data,
	          &invalid_sid_io_handle,
	          &invalid_sid_record_vals,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "invalid_sid_record_vals",
	 invalid_sid_record_vals );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_utf8_xml_string_size(
	          invalid_sid_record_vals,
	          &utf8_string_size,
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

	result = evtx_test_record_values_close_source(
	          &invalid_sid_chunk_data,
	          &invalid_sid_io_handle,
	          &invalid_sid_record_vals,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "invalid_sid_record_vals",
	 invalid_sid_record_vals );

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
	evtx_test_record_values_close_source(
	 &invalid_sid_chunk_data,
	 &invalid_sid_io_handle,
	 &invalid_sid_record_vals,
	 NULL );

	return( 0 );
}

/* Tests the libevtx_record_values_get_utf8_xml_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf8_xml_string(
     libevtx_record_values_t *record_values )
{
	uint8_t utf8_string[ 4096 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf8_xml_string(
		          record_values,
		          utf8_string,
		          4096,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_utf8_xml_string(
	          NULL,
	          utf8_string,
	          64,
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

	result = libevtx_record_values_get_utf8_xml_string(
	          record_values,
	          utf8_string,
	          1,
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

/* Tests the libevtx_record_values_get_utf16_xml_string_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_xml_string_size(
     libevtx_record_values_t *record_values )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_xml_string_size(
		          record_values,
		          &utf16_string_size,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_xml_string_size(
	          NULL,
	          &utf16_string_size,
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

/* Tests the libevtx_record_values_get_utf16_xml_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_get_utf16_xml_string(
     libevtx_record_values_t *record_values )
{
	uint16_t utf16_string[ 4096 ];

	libcerror_error_t *error = NULL;
	int pass                 = 0;
	int result               = 0;

	/* Test regular cases
	 */
	for( pass = 0;
	     pass < 2;
	     pass++ )
	{
		result = libevtx_record_values_get_utf16_xml_string(
		          record_values,
		          utf16_string,
		          4096,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libevtx_record_values_get_utf16_xml_string(
	          NULL,
	          utf16_string,
	          64,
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

	result = libevtx_record_values_get_utf16_xml_string(
	          record_values,
	          utf16_string,
	          1,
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

/* Tests record values getters when system elements exist without expected attributes
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_missing_attributes(
     void )
{
	uint8_t data[ 16 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error               = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_values_t *record_values = NULL;
	uint8_t *chunk_data                    = NULL;
	size_t data_size                       = 0;
	size_t string_size                     = 0;
	uint64_t creation_time                 = 0;
	uint32_t qualifiers                    = 0;
	int result                             = 0;

	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_MISSING_ATTRIBUTES,
	          &chunk_data,
	          &io_handle,
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_creation_time(
	          record_values,
	          &creation_time,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_event_identifier_qualifiers(
	          record_values,
	          &qualifiers,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf8_source_name_size(
	          record_values,
	          &string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf8_source_name(
	          record_values,
	          utf8_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf16_source_name_size(
	          record_values,
	          &string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf16_source_name(
	          record_values,
	          utf16_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf8_provider_identifier_size(
	          record_values,
	          &string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf8_provider_identifier(
	          record_values,
	          utf8_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf16_provider_identifier_size(
	          record_values,
	          &string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf16_provider_identifier(
	          record_values,
	          utf16_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf8_user_security_identifier_size(
	          record_values,
	          &string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf8_user_security_identifier(
	          record_values,
	          utf8_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf16_user_security_identifier_size(
	          record_values,
	          &string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_utf16_user_security_identifier(
	          record_values,
	          utf16_string,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_data_size(
	          record_values,
	          io_handle,
	          &data_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	result = libevtx_record_values_get_data(
	          record_values,
	          io_handle,
	          data,
	          16,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &chunk_data,
	          &io_handle,
	          &record_values,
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
	evtx_test_record_values_close_source(
	 &chunk_data,
	 &io_handle,
	 &record_values,
	 NULL );

	return( 0 );
}

/* Tests XML string formatting with empty attribute and binary data attributes
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_empty_attr_and_binary(
     void )
{
	libcerror_error_t *error               = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_values_t *record_values = NULL;
	uint16_t *utf16_string                 = NULL;
	uint8_t *chunk_data                    = NULL;
	uint8_t *utf8_string                   = NULL;
	size_t utf16_string_size               = 0;
	size_t utf8_string_size                = 0;
	int result                             = 0;

	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_EMPTY_ATTR_AND_BINARY,
	          &chunk_data,
	          &io_handle,
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_get_utf8_xml_string_size(
	          record_values,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_GREATER_THAN_INT(
	 "utf8_string_size",
	 (int) utf8_string_size,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_string = (uint8_t *) memory_allocate(
	                           sizeof( uint8_t ) * utf8_string_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "utf8_string",
	 utf8_string );

	result = libevtx_record_values_get_utf8_xml_string(
	          record_values,
	          utf8_string,
	          utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 utf8_string );

	utf8_string = NULL;

	result = libevtx_record_values_get_utf16_xml_string_size(
	          record_values,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_GREATER_THAN_INT(
	 "utf16_string_size",
	 (int) utf16_string_size,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_string = (uint16_t *) memory_allocate(
	                             sizeof( uint16_t ) * utf16_string_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "utf16_string",
	 utf16_string );

	result = libevtx_record_values_get_utf16_xml_string(
	          record_values,
	          utf16_string,
	          utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 utf16_string );

	utf16_string = NULL;

	result = evtx_test_record_values_close_source(
	          &chunk_data,
	          &io_handle,
	          &record_values,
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
	if( utf16_string != NULL )
	{
		memory_free(
		 utf16_string );
	}
	if( utf8_string != NULL )
	{
		memory_free(
		 utf8_string );
	}
	evtx_test_record_values_close_source(
	 &chunk_data,
	 &io_handle,
	 &record_values,
	 NULL );

	return( 0 );
}

/* Tests lazy libevtx_record_values_parse_data invocation from string and data getters
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_values_lazy_parse_data(
     void )
{
	uint8_t data[ 64 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error               = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_values_t *record_values = NULL;
	uint8_t *chunk_data                    = NULL;
	size_t string_size                     = 0;
	int getter_index                       = 0;
	int result                             = 0;

	for( getter_index = 0;
	     getter_index < 5;
	     getter_index++ )
	{
		result = evtx_test_record_values_open_source(
		          EVTX_TEST_RECORD_MODE_FULL,
		          &chunk_data,
		          &io_handle,
		          &record_values,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NOT_NULL(
		 "record_values",
		 record_values );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( getter_index == 0 )
		{
			result = libevtx_record_values_get_utf8_string_size(
			          record_values,
			          io_handle,
			          0,
			          &string_size,
			          &error );
		}
		else if( getter_index == 1 )
		{
			result = libevtx_record_values_get_utf8_string(
			          record_values,
			          io_handle,
			          0,
			          utf8_string,
			          64,
			          &error );
		}
		else if( getter_index == 2 )
		{
			result = libevtx_record_values_get_utf16_string_size(
			          record_values,
			          io_handle,
			          0,
			          &string_size,
			          &error );
		}
		else if( getter_index == 3 )
		{
			result = libevtx_record_values_get_utf16_string(
			          record_values,
			          io_handle,
			          0,
			          utf16_string,
			          64,
			          &error );
		}
		else
		{
			result = libevtx_record_values_get_data(
			          record_values,
			          io_handle,
			          data,
			          64,
			          &error );
		}
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = evtx_test_record_values_close_source(
		          &chunk_data,
		          &io_handle,
		          &record_values,
		          &error );

		EVTX_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		EVTX_TEST_ASSERT_IS_NULL(
		 "record_values",
		 record_values );

		EVTX_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	evtx_test_record_values_close_source(
	 &chunk_data,
	 &io_handle,
	 &record_values,
	 NULL );

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */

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
#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) && ( !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) )
	libcerror_error_t *error                       = NULL;
	libevtx_io_handle_t *io_handle                 = NULL;
	libevtx_io_handle_t *minimal_io_handle         = NULL;
	libevtx_record_values_t *empty_record_values   = NULL;
	libevtx_record_values_t *minimal_record_values = NULL;
	libevtx_record_values_t *record_values         = NULL;
	uint8_t *chunk_data                            = NULL;
	uint8_t *minimal_chunk_data                    = NULL;
	int result                                     = 0;
#endif

	EVTX_TEST_UNREFERENCED_PARAMETER( argc )
	EVTX_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

	EVTX_TEST_RUN(
	 "libevtx_record_values_initialize",
	 evtx_test_record_values_initialize );

	EVTX_TEST_RUN(
	 "libevtx_record_values_free",
	 evtx_test_record_values_free );

	EVTX_TEST_RUN(
	 "libevtx_record_values_clone",
	 evtx_test_record_values_clone );

	EVTX_TEST_RUN(
	 "libevtx_record_values_read_header",
	 evtx_test_record_values_read_header );

	EVTX_TEST_RUN(
	 "libevtx_record_values_read_xml_document",
	 evtx_test_record_values_read_xml_document );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize record values for tests
	 */
	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_FULL,
	          &chunk_data,
	          &io_handle,
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_open_source(
	          EVTX_TEST_RECORD_MODE_MINIMAL,
	          &minimal_chunk_data,
	          &minimal_io_handle,
	          &minimal_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "minimal_record_values",
	 minimal_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_values_initialize(
	          &empty_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "empty_record_values",
	 empty_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_event_identifier",
	 evtx_test_record_values_get_event_identifier,
	 record_values,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_event_identifier_qualifiers",
	 evtx_test_record_values_get_event_identifier_qualifiers,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_event_version",
	 evtx_test_record_values_get_event_version,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_creation_time",
	 evtx_test_record_values_get_creation_time,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_written_time",
	 evtx_test_record_values_get_written_time,
	 record_values,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_event_level",
	 evtx_test_record_values_get_event_level,
	 record_values,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_source_name_size",
	 evtx_test_record_values_get_utf8_source_name_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_source_name",
	 evtx_test_record_values_get_utf8_source_name,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_source_name_size",
	 evtx_test_record_values_get_utf16_source_name_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_source_name",
	 evtx_test_record_values_get_utf16_source_name,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_provider_identifier_size",
	 evtx_test_record_values_get_utf8_provider_identifier_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_provider_identifier",
	 evtx_test_record_values_get_utf8_provider_identifier,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_provider_identifier_size",
	 evtx_test_record_values_get_utf16_provider_identifier_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_provider_identifier",
	 evtx_test_record_values_get_utf16_provider_identifier,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_channel_name_size",
	 evtx_test_record_values_get_utf8_channel_name_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_channel_name",
	 evtx_test_record_values_get_utf8_channel_name,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_channel_name_size",
	 evtx_test_record_values_get_utf16_channel_name_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_channel_name",
	 evtx_test_record_values_get_utf16_channel_name,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_computer_name_size",
	 evtx_test_record_values_get_utf8_computer_name_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_computer_name",
	 evtx_test_record_values_get_utf8_computer_name,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_computer_name_size",
	 evtx_test_record_values_get_utf16_computer_name_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_computer_name",
	 evtx_test_record_values_get_utf16_computer_name,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_user_security_identifier_size",
	 evtx_test_record_values_get_utf8_user_security_identifier_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_user_security_identifier",
	 evtx_test_record_values_get_utf8_user_security_identifier,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_user_security_identifier_size",
	 evtx_test_record_values_get_utf16_user_security_identifier_size,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_user_security_identifier",
	 evtx_test_record_values_get_utf16_user_security_identifier,
	 record_values,
	 minimal_record_values,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_number_of_strings",
	 evtx_test_record_values_get_number_of_strings,
	 record_values,
	 io_handle,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_string_size",
	 evtx_test_record_values_get_utf8_string_size,
	 record_values,
	 io_handle,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_string",
	 evtx_test_record_values_get_utf8_string,
	 record_values,
	 io_handle,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_string_size",
	 evtx_test_record_values_get_utf16_string_size,
	 record_values,
	 io_handle,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_string",
	 evtx_test_record_values_get_utf16_string,
	 record_values,
	 io_handle,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_parse_data",
	 evtx_test_record_values_parse_data,
	 record_values,
	 io_handle,
	 minimal_record_values,
	 minimal_io_handle );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_data_size",
	 evtx_test_record_values_get_data_size,
	 record_values,
	 io_handle,
	 minimal_record_values,
	 minimal_io_handle,
	 empty_record_values );

	evtx_test_record_values_reset_cached_values(
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_data",
	 evtx_test_record_values_get_data,
	 record_values,
	 io_handle,
	 minimal_record_values,
	 minimal_io_handle,
	 empty_record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_xml_string_size",
	 evtx_test_record_values_get_utf8_xml_string_size,
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf8_xml_string",
	 evtx_test_record_values_get_utf8_xml_string,
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_xml_string_size",
	 evtx_test_record_values_get_utf16_xml_string_size,
	 record_values );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_values_get_utf16_xml_string",
	 evtx_test_record_values_get_utf16_xml_string,
	 record_values );

	EVTX_TEST_RUN(
	 "libevtx_record_values_missing_attributes",
	 evtx_test_record_values_missing_attributes );

	EVTX_TEST_RUN(
	 "libevtx_record_values_empty_attr_and_binary",
	 evtx_test_record_values_empty_attr_and_binary );

	EVTX_TEST_RUN(
	 "libevtx_record_values_lazy_parse_data",
	 evtx_test_record_values_lazy_parse_data );

	/* Clean up
	 */
	result = libevtx_record_values_free(
	          &empty_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "empty_record_values",
	 empty_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &minimal_chunk_data,
	          &minimal_io_handle,
	          &minimal_record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "minimal_record_values",
	 minimal_record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_values_close_source(
	          &chunk_data,
	          &io_handle,
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "record_values",
	 record_values );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

on_error:
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_record_values != NULL )
	{
		libevtx_record_values_free(
		 &empty_record_values,
		 NULL );
	}
	evtx_test_record_values_close_source(
	 &minimal_chunk_data,
	 &minimal_io_handle,
	 &minimal_record_values,
	 NULL );

	evtx_test_record_values_close_source(
	 &chunk_data,
	 &io_handle,
	 &record_values,
	 NULL );
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */
}

/*
 * Library record type test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_data.h"
#include "evtx_test_functions.h"
#include "evtx_test_libbfio.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_libevtx.h"
#include "evtx_test_macros.h"
#include "evtx_test_memory.h"
#include "evtx_test_unused.h"

#include "../libevtx/libevtx_definitions.h"
#include "../libevtx/libevtx_io_handle.h"
#include "../libevtx/libevtx_record.h"
#include "../libevtx/libevtx_record_values.h"

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

/* Creates and opens a synthetic source record
 * Returns 1 if successful or -1 on error
 */
int evtx_test_record_open_source(
     int mode,
     uint8_t **chunk_data,
     libevtx_io_handle_t **io_handle,
     libevtx_record_values_t **record_values,
     libevtx_record_t **record,
     libcerror_error_t **error )
{
	libevtx_io_handle_t *safe_io_handle         = NULL;
	libevtx_record_t *safe_record               = NULL;
	libevtx_record_values_t *safe_record_values = NULL;
	uint8_t *safe_chunk_data                    = NULL;
	static char *function                       = "evtx_test_record_open_source";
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
	if( record == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid record.",
		 function );

		return( -1 );
	}
	safe_chunk_data = (uint8_t *) memory_allocate(
	                               4096 );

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
	     4096 ) == NULL )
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
	     4096,
	     512,
	     42,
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
	safe_record_values->offset = 4608;

	if( libevtx_record_values_read_header(
	     safe_record_values,
	     safe_io_handle,
	     safe_chunk_data,
	     4096,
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
	     4096,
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
	if( libevtx_record_initialize(
	     &safe_record,
	     safe_io_handle,
	     NULL,
	     safe_record_values,
	     0,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize record.",
		 function );

		goto on_error;
	}
	*chunk_data    = safe_chunk_data;
	*io_handle     = safe_io_handle;
	*record_values = safe_record_values;
	*record        = safe_record;

	return( 1 );

on_error:
	if( safe_record != NULL )
	{
		libevtx_record_free(
		 &safe_record,
		 NULL );
	}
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

/* Closes and frees a synthetic source record
 * Returns 0 if successful or -1 on error
 */
int evtx_test_record_close_source(
     uint8_t **chunk_data,
     libevtx_io_handle_t **io_handle,
     libevtx_record_values_t **record_values,
     libevtx_record_t **record,
     libcerror_error_t **error )
{
	static char *function = "evtx_test_record_close_source";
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
	if( record == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid record.",
		 function );

		return( -1 );
	}
	if( *record != NULL )
	{
		if( libevtx_record_free(
		     record,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
			 "%s: unable to free record.",
			 function );

			result = -1;
		}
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

/* Tests the libevtx_record_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_initialize(
     void )
{
	uint8_t dummy_data[ 16 ];

	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_t *record               = NULL;
	libevtx_record_values_t *record_values = NULL;
	void *memset_result                    = NULL;
	int result                             = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 1;
	int number_of_memset_fail_tests        = 1;
	int test_number                        = 0;
#endif

	/* Initialize test
	 */
	memset_result = memory_set(
	                 dummy_data,
	                 0,
	                 sizeof( uint8_t ) * 16 );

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

	result = evtx_test_open_file_io_handle(
	          &file_io_handle,
	          dummy_data,
	          sizeof( uint8_t ) * 16,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevtx_record_initialize(
	          &record,
	          io_handle,
	          file_io_handle,
	          record_values,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_free(
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_initialize(
	          &record,
	          io_handle,
	          file_io_handle,
	          record_values,
	          LIBEVTX_RECORD_FLAG_MANAGED_FILE_IO_HANDLE,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_record_free(
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_initialize(
	          NULL,
	          io_handle,
	          file_io_handle,
	          record_values,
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

	record = (libevtx_record_t *) 0x12345678UL;

	result = libevtx_record_initialize(
	          &record,
	          io_handle,
	          file_io_handle,
	          record_values,
	          0,
	          &error );

	record = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libevtx_record_initialize(
	          &record,
	          io_handle,
	          file_io_handle,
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

	result = libevtx_record_initialize(
	          &record,
	          io_handle,
	          file_io_handle,
	          record_values,
	          0xff,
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

	result = libevtx_record_initialize(
	          &record,
	          io_handle,
	          NULL,
	          record_values,
	          LIBEVTX_RECORD_FLAG_MANAGED_FILE_IO_HANDLE,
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

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libevtx_record_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = libevtx_record_initialize(
		          &record,
		          io_handle,
		          file_io_handle,
		          record_values,
		          0,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( record != NULL )
			{
				libevtx_record_free(
				 &record,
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
			 "record",
			 record );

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
		/* Test libevtx_record_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = libevtx_record_initialize(
		          &record,
		          io_handle,
		          file_io_handle,
		          record_values,
		          0,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( record != NULL )
			{
				libevtx_record_free(
				 &record,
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
			 "record",
			 record );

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
	result = evtx_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		evtx_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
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
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */

/* Tests the libevtx_record_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevtx_record_free(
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

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

/* Tests the libevtx_record_get_offset function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_offset(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_offset(
	          record,
	          &offset,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 4608 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_offset(
	          NULL,
	          &offset,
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

	result = libevtx_record_get_offset(
	          record,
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

/* Tests the libevtx_record_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_identifier(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	uint64_t identifier      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_identifier(
	          record,
	          &identifier,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT64(
	 "identifier",
	 identifier,
	 (uint64_t) 42 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_identifier(
	          NULL,
	          &identifier,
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

	result = libevtx_record_get_identifier(
	          record,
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

/* Tests the libevtx_record_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_creation_time(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	uint64_t creation_time   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_creation_time(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_creation_time(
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

	result = libevtx_record_get_creation_time(
	          record,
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

/* Tests the libevtx_record_get_written_time function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_written_time(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	uint64_t written_time    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_written_time(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_written_time(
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

	result = libevtx_record_get_written_time(
	          record,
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

/* Tests the libevtx_record_get_event_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_event_identifier(
     libevtx_record_t *record )
{
	libcerror_error_t *error  = NULL;
	uint32_t event_identifier = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_event_identifier(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_event_identifier(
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

	result = libevtx_record_get_event_identifier(
	          record,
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

/* Tests the libevtx_record_get_event_identifier_qualifiers function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_event_identifier_qualifiers(
     libevtx_record_t *record )
{
	libcerror_error_t *error             = NULL;
	uint32_t event_identifier_qualifiers = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_event_identifier_qualifiers(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_event_identifier_qualifiers(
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

	result = libevtx_record_get_event_identifier_qualifiers(
	          record,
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

/* Tests the libevtx_record_get_event_version function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_event_version(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	uint8_t event_version    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_event_version(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_event_version(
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

	result = libevtx_record_get_event_version(
	          record,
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

/* Tests the libevtx_record_get_event_level function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_event_level(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	uint8_t event_level      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_event_level(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_event_level(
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

	result = libevtx_record_get_event_level(
	          record,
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

/* Tests the libevtx_record_get_utf8_source_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_source_name_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_source_name_size(
	          record,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 11 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_source_name_size(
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

	result = libevtx_record_get_utf8_source_name_size(
	          record,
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

/* Tests the libevtx_record_get_utf8_source_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_source_name(
     libevtx_record_t *record )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_source_name(
	          record,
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

	result = narrow_string_compare(
	          (char *) utf8_string,
	          "TestSource",
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_source_name(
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

	result = libevtx_record_get_utf8_source_name(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf8_source_name(
	          record,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf16_source_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_source_name_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_source_name_size(
	          record,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 11 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_source_name_size(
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

	result = libevtx_record_get_utf16_source_name_size(
	          record,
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

/* Tests the libevtx_record_get_utf16_source_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_source_name(
     libevtx_record_t *record )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_source_name(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_source_name(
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

	result = libevtx_record_get_utf16_source_name(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf16_source_name(
	          record,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf8_provider_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_provider_identifier_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_provider_identifier_size(
	          record,
	          &utf8_string_size,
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
	result = libevtx_record_get_utf8_provider_identifier_size(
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

	result = libevtx_record_get_utf8_provider_identifier_size(
	          record,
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

/* Tests the libevtx_record_get_utf8_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_provider_identifier(
     libevtx_record_t *record )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_provider_identifier(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_provider_identifier(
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

	result = libevtx_record_get_utf8_provider_identifier(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf8_provider_identifier(
	          record,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf16_provider_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_provider_identifier_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_provider_identifier_size(
	          record,
	          &utf16_string_size,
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
	result = libevtx_record_get_utf16_provider_identifier_size(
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

	result = libevtx_record_get_utf16_provider_identifier_size(
	          record,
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

/* Tests the libevtx_record_get_utf16_provider_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_provider_identifier(
     libevtx_record_t *record )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_provider_identifier(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_provider_identifier(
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

	result = libevtx_record_get_utf16_provider_identifier(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf16_provider_identifier(
	          record,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf8_channel_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_channel_name_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_channel_name_size(
	          record,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 12 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_channel_name_size(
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

	result = libevtx_record_get_utf8_channel_name_size(
	          record,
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

/* Tests the libevtx_record_get_utf8_channel_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_channel_name(
     libevtx_record_t *record )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_channel_name(
	          record,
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

	result = narrow_string_compare(
	          (char *) utf8_string,
	          "Application",
	          12 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_channel_name(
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

	result = libevtx_record_get_utf8_channel_name(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf8_channel_name(
	          record,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf16_channel_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_channel_name_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_channel_name_size(
	          record,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 12 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_channel_name_size(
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

	result = libevtx_record_get_utf16_channel_name_size(
	          record,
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

/* Tests the libevtx_record_get_utf16_channel_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_channel_name(
     libevtx_record_t *record )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_channel_name(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_channel_name(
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

	result = libevtx_record_get_utf16_channel_name(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf16_channel_name(
	          record,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf8_computer_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_computer_name_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_computer_name_size(
	          record,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 8 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_computer_name_size(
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

	result = libevtx_record_get_utf8_computer_name_size(
	          record,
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

/* Tests the libevtx_record_get_utf8_computer_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_computer_name(
     libevtx_record_t *record )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_computer_name(
	          record,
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

	result = narrow_string_compare(
	          (char *) utf8_string,
	          "TEST-PC",
	          8 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_computer_name(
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

	result = libevtx_record_get_utf8_computer_name(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf8_computer_name(
	          record,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf16_computer_name_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_computer_name_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_computer_name_size(
	          record,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 8 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_computer_name_size(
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

	result = libevtx_record_get_utf16_computer_name_size(
	          record,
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

/* Tests the libevtx_record_get_utf16_computer_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_computer_name(
     libevtx_record_t *record )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_computer_name(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_computer_name(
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

	result = libevtx_record_get_utf16_computer_name(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf16_computer_name(
	          record,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf8_user_security_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_user_security_identifier_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_user_security_identifier_size(
	          record,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 9 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_user_security_identifier_size(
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

	result = libevtx_record_get_utf8_user_security_identifier_size(
	          record,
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

/* Tests the libevtx_record_get_utf8_user_security_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_user_security_identifier(
     libevtx_record_t *record )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_user_security_identifier(
	          record,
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

	result = narrow_string_compare(
	          (char *) utf8_string,
	          "S-1-5-18",
	          9 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_user_security_identifier(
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

	result = libevtx_record_get_utf8_user_security_identifier(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf8_user_security_identifier(
	          record,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf16_user_security_identifier_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_user_security_identifier_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_user_security_identifier_size(
	          record,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 9 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_user_security_identifier_size(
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

	result = libevtx_record_get_utf16_user_security_identifier_size(
	          record,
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

/* Tests the libevtx_record_get_utf16_user_security_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_user_security_identifier(
     libevtx_record_t *record )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_user_security_identifier(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_user_security_identifier(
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

	result = libevtx_record_get_utf16_user_security_identifier(
	          record,
	          NULL,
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

	result = libevtx_record_get_utf16_user_security_identifier(
	          record,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_parse_data_with_template_definition function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_parse_data_with_template_definition(
     void )
{
	libcerror_error_t *error                           = NULL;
	libevtx_io_handle_t *io_handle                     = NULL;
	libevtx_record_t *record                           = NULL;
	libevtx_record_values_t *record_values             = NULL;
	libevtx_template_definition_t *template_definition = NULL;
	uint8_t *chunk_data                                = NULL;
	int result                                         = 0;

	/* Initialize test
	 */
	result = evtx_test_record_open_source(
	          EVTX_TEST_RECORD_MODE_FULL,
	          &chunk_data,
	          &io_handle,
	          &record_values,
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	/* Test regular cases
	 */
	result = libevtx_record_parse_data_with_template_definition(
	          record,
	          template_definition,
	          &error );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_parse_data_with_template_definition(
	          NULL,
	          template_definition,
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

	result = libevtx_record_parse_data_with_template_definition(
	          record,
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

	result = libevtx_record_parse_data_with_template_definition(
	          record,
	          template_definition,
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
	result = libevtx_template_definition_free(
	          &template_definition,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "template_definition",
	 template_definition );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_record_close_source(
	          &chunk_data,
	          &io_handle,
	          &record_values,
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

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
	if( template_definition != NULL )
	{
		libevtx_template_definition_free(
		 &template_definition,
		 NULL );
	}
	evtx_test_record_close_source(
	 &chunk_data,
	 &io_handle,
	 &record_values,
	 &record,
	 NULL );

	return( 0 );
}

/* Tests the libevtx_record_get_number_of_strings function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_number_of_strings(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	int number_of_strings    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_number_of_strings(
	          record,
	          &number_of_strings,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_strings",
	 number_of_strings,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_number_of_strings(
	          NULL,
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

	result = libevtx_record_get_number_of_strings(
	          record,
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

/* Tests the libevtx_record_get_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_string_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_string_size(
	          record,
	          0,
	          &utf8_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 11 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_string_size(
	          NULL,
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

	result = libevtx_record_get_utf8_string_size(
	          record,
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

	result = libevtx_record_get_utf8_string_size(
	          record,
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

/* Tests the libevtx_record_get_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_string(
     libevtx_record_t *record )
{
	uint8_t utf8_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_string(
	          record,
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

	result = narrow_string_compare(
	          (char *) utf8_string,
	          "FirstValue",
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_string(
	          NULL,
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

	result = libevtx_record_get_utf8_string(
	          record,
	          99,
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

	result = libevtx_record_get_utf8_string(
	          record,
	          0,
	          NULL,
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

	result = libevtx_record_get_utf8_string(
	          record,
	          0,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_string_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_string_size(
	          record,
	          0,
	          &utf16_string_size,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 11 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_string_size(
	          NULL,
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

	result = libevtx_record_get_utf16_string_size(
	          record,
	          99,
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

	result = libevtx_record_get_utf16_string_size(
	          record,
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

/* Tests the libevtx_record_get_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_string(
     libevtx_record_t *record )
{
	uint16_t utf16_string[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_string(
	          record,
	          0,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_string(
	          NULL,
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

	result = libevtx_record_get_utf16_string(
	          record,
	          99,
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

	result = libevtx_record_get_utf16_string(
	          record,
	          0,
	          NULL,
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

	result = libevtx_record_get_utf16_string(
	          record,
	          0,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_data_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_data_size(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_data_size(
	          NULL,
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

	result = libevtx_record_get_data_size(
	          record,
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

/* Tests the libevtx_record_get_data function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_data(
     libevtx_record_t *record )
{
	uint8_t data[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_data(
	          record,
	          data,
	          4,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT8(
	 "data[ 0 ]",
	 data[ 0 ],
	 0xde );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_record_get_data(
	          NULL,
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

	result = libevtx_record_get_data(
	          record,
	          NULL,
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

	result = libevtx_record_get_data(
	          record,
	          data,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf8_xml_string_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_xml_string_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_xml_string_size(
	          record,
	          &utf8_string_size,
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
	result = libevtx_record_get_utf8_xml_string_size(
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

	result = libevtx_record_get_utf8_xml_string_size(
	          record,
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

/* Tests the libevtx_record_get_utf8_xml_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf8_xml_string(
     libevtx_record_t *record )
{
	uint8_t utf8_string[ 4096 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf8_xml_string(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf8_xml_string(
	          NULL,
	          utf8_string,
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

	result = libevtx_record_get_utf8_xml_string(
	          record,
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

	result = libevtx_record_get_utf8_xml_string(
	          record,
	          utf8_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_record_get_utf16_xml_string_size function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_xml_string_size(
     libevtx_record_t *record )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_xml_string_size(
	          record,
	          &utf16_string_size,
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
	result = libevtx_record_get_utf16_xml_string_size(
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

	result = libevtx_record_get_utf16_xml_string_size(
	          record,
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

/* Tests the libevtx_record_get_utf16_xml_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_record_get_utf16_xml_string(
     libevtx_record_t *record )
{
	uint16_t utf16_string[ 4096 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_record_get_utf16_xml_string(
	          record,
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

	/* Test error cases
	 */
	result = libevtx_record_get_utf16_xml_string(
	          NULL,
	          utf16_string,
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

	result = libevtx_record_get_utf16_xml_string(
	          record,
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

	result = libevtx_record_get_utf16_xml_string(
	          record,
	          utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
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
	libcerror_error_t *error               = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_t *record               = NULL;
	libevtx_record_values_t *record_values = NULL;
	uint8_t *chunk_data                    = NULL;
	int result                             = 0;
#endif

	EVTX_TEST_UNREFERENCED_PARAMETER( argc )
	EVTX_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

	EVTX_TEST_RUN(
	 "libevtx_record_initialize",
	 evtx_test_record_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */

	EVTX_TEST_RUN(
	 "libevtx_record_free",
	 evtx_test_record_free );

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) && ( !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) )

	/* Initialize record for tests
	 */
	result = evtx_test_record_open_source(
	          EVTX_TEST_RECORD_MODE_FULL,
	          &chunk_data,
	          &io_handle,
	          &record_values,
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_offset",
	 evtx_test_record_get_offset,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_identifier",
	 evtx_test_record_get_identifier,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_creation_time",
	 evtx_test_record_get_creation_time,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_written_time",
	 evtx_test_record_get_written_time,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_event_identifier",
	 evtx_test_record_get_event_identifier,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_event_identifier_qualifiers",
	 evtx_test_record_get_event_identifier_qualifiers,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_event_version",
	 evtx_test_record_get_event_version,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_event_level",
	 evtx_test_record_get_event_level,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_source_name_size",
	 evtx_test_record_get_utf8_source_name_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_source_name",
	 evtx_test_record_get_utf8_source_name,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_source_name_size",
	 evtx_test_record_get_utf16_source_name_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_source_name",
	 evtx_test_record_get_utf16_source_name,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_provider_identifier_size",
	 evtx_test_record_get_utf8_provider_identifier_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_provider_identifier",
	 evtx_test_record_get_utf8_provider_identifier,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_provider_identifier_size",
	 evtx_test_record_get_utf16_provider_identifier_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_provider_identifier",
	 evtx_test_record_get_utf16_provider_identifier,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_channel_name_size",
	 evtx_test_record_get_utf8_channel_name_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_channel_name",
	 evtx_test_record_get_utf8_channel_name,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_channel_name_size",
	 evtx_test_record_get_utf16_channel_name_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_channel_name",
	 evtx_test_record_get_utf16_channel_name,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_computer_name_size",
	 evtx_test_record_get_utf8_computer_name_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_computer_name",
	 evtx_test_record_get_utf8_computer_name,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_computer_name_size",
	 evtx_test_record_get_utf16_computer_name_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_computer_name",
	 evtx_test_record_get_utf16_computer_name,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_user_security_identifier_size",
	 evtx_test_record_get_utf8_user_security_identifier_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_user_security_identifier",
	 evtx_test_record_get_utf8_user_security_identifier,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_user_security_identifier_size",
	 evtx_test_record_get_utf16_user_security_identifier_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_user_security_identifier",
	 evtx_test_record_get_utf16_user_security_identifier,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_number_of_strings",
	 evtx_test_record_get_number_of_strings,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_string_size",
	 evtx_test_record_get_utf8_string_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_string",
	 evtx_test_record_get_utf8_string,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_string_size",
	 evtx_test_record_get_utf16_string_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_string",
	 evtx_test_record_get_utf16_string,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_data_size",
	 evtx_test_record_get_data_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_data",
	 evtx_test_record_get_data,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_xml_string_size",
	 evtx_test_record_get_utf8_xml_string_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf8_xml_string",
	 evtx_test_record_get_utf8_xml_string,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_xml_string_size",
	 evtx_test_record_get_utf16_xml_string_size,
	 record );

	EVTX_TEST_RUN_WITH_ARGS(
	 "libevtx_record_get_utf16_xml_string",
	 evtx_test_record_get_utf16_xml_string,
	 record );

	EVTX_TEST_RUN(
	 "libevtx_record_parse_data_with_template_definition",
	 evtx_test_record_parse_data_with_template_definition );

	/* Clean up
	 */
	result = evtx_test_record_close_source(
	          &chunk_data,
	          &io_handle,
	          &record_values,
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) && ( !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) ) */

	return( EXIT_SUCCESS );

on_error:
#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) && ( !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) )
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	evtx_test_record_close_source(
	 &chunk_data,
	 &io_handle,
	 &record_values,
	 &record,
	 NULL );
#endif
	return( EXIT_FAILURE );
}

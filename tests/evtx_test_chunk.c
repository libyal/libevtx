/*
 * Library chunk type test program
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
#include "evtx_test_functions.h"
#include "evtx_test_libbfio.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_libevtx.h"
#include "evtx_test_macros.h"
#include "evtx_test_memory.h"
#include "evtx_test_unused.h"

#include "../libevtx/libevtx_byte_stream.h"
#include "../libevtx/libevtx_checksum.h"
#include "../libevtx/libevtx_chunk.h"
#include "../libevtx/libevtx_definitions.h"
#include "../libevtx/libevtx_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

uint8_t evtx_test_checksum_data1[ 9 ] = {
	0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39
};

/* Tests the libevtx_byte_stream_check_for_zero_byte_fill function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_byte_stream_check_for_zero_byte_fill(
     void )
{
	uint8_t buffer[ 64 ];

	libcerror_error_t *error = NULL;
	void *memset_result      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 buffer,
	                 0,
	                 sizeof( uint8_t ) * 64 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test regular cases
	 */
	result = libevtx_byte_stream_check_for_zero_byte_fill(
	          buffer,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_byte_stream_check_for_zero_byte_fill(
	          buffer,
	          5,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_byte_stream_check_for_zero_byte_fill(
	          buffer,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_byte_stream_check_for_zero_byte_fill(
	          &( buffer[ 1 ] ),
	          63,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Non-zero in unaligned prefix
	 */
	buffer[ 2 ] = 0x01;

	result = libevtx_byte_stream_check_for_zero_byte_fill(
	          &( buffer[ 1 ] ),
	          63,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	buffer[ 2 ] = 0x00;

	/* Non-zero in aligned body
	 */
	buffer[ 24 ] = 0x01;

	result = libevtx_byte_stream_check_for_zero_byte_fill(
	          buffer,
	          64,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	buffer[ 24 ] = 0x00;

	/* Non-zero in trailing bytes
	 */
	buffer[ 63 ] = 0x01;

	result = libevtx_byte_stream_check_for_zero_byte_fill(
	          buffer,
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
	result = libevtx_byte_stream_check_for_zero_byte_fill(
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

	result = libevtx_byte_stream_check_for_zero_byte_fill(
	          buffer,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libevtx_checksum_calculate_little_endian_crc32 function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_checksum_calculate_little_endian_crc32(
     void )
{
	libcerror_error_t *error = NULL;
	uint32_t checksum        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_checksum_calculate_little_endian_crc32(
	          &checksum,
	          evtx_test_checksum_data1,
	          9,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "checksum",
	 checksum,
	 (uint32_t) 0xcbf43926UL );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_checksum_calculate_little_endian_crc32(
	          NULL,
	          evtx_test_checksum_data1,
	          9,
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

	result = libevtx_checksum_calculate_little_endian_crc32(
	          &checksum,
	          NULL,
	          9,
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

	result = libevtx_checksum_calculate_little_endian_crc32(
	          &checksum,
	          evtx_test_checksum_data1,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libevtx_checksum_calculate_little_endian_weak_crc32 function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_checksum_calculate_little_endian_weak_crc32(
     void )
{
	libcerror_error_t *error = NULL;
	uint32_t checksum        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libevtx_checksum_calculate_little_endian_weak_crc32(
	          &checksum,
	          evtx_test_checksum_data1,
	          9,
	          (uint32_t) 0xffffffffUL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "checksum",
	 ( checksum ^ (uint32_t) 0xffffffffUL ),
	 (uint32_t) 0xcbf43926UL );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_checksum_calculate_little_endian_weak_crc32(
	          NULL,
	          evtx_test_checksum_data1,
	          9,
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

	result = libevtx_checksum_calculate_little_endian_weak_crc32(
	          &checksum,
	          NULL,
	          9,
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

	result = libevtx_checksum_calculate_little_endian_weak_crc32(
	          &checksum,
	          evtx_test_checksum_data1,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libevtx_chunk_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunk_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libevtx_chunk_t *chunk          = NULL;
	int result                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libevtx_chunk_initialize(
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

	chunk = (libevtx_chunk_t *) 0x12345678UL;

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	chunk = NULL;

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libevtx_chunk_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = libevtx_chunk_initialize(
		          &chunk,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( chunk != NULL )
			{
				libevtx_chunk_free(
				 &chunk,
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
			 "chunk",
			 chunk );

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
		/* Test libevtx_chunk_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = libevtx_chunk_initialize(
		          &chunk,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( chunk != NULL )
			{
				libevtx_chunk_free(
				 &chunk,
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
			 "chunk",
			 chunk );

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
	if( chunk != NULL )
	{
		libevtx_chunk_free(
		 &chunk,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevtx_chunk_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunk_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libevtx_chunk_free(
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

/* Tests the libevtx_chunk_read function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunk_read(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libevtx_chunk_t *chunk           = NULL;
	libevtx_io_handle_t *io_handle   = NULL;
	uint8_t *chunk_data              = NULL;
	void *memset_result              = NULL;
	size_t first_record_offset       = 0;
	uint32_t free_space_offset       = 0;
	uint16_t number_of_records       = 0;
	int result                       = 0;

	/* Initialize test
	 */
	chunk_data = (uint8_t *) memory_allocate(
	                          65536 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_data",
	 chunk_data );

	result = evtx_test_data_build_chunk(
	          chunk_data,
	          1,
	          NULL,
	          NULL,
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

	result = evtx_test_open_file_io_handle(
	          &file_io_handle,
	          chunk_data,
	          65536,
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

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_UINT8(
	 "chunk->flags",
	 chunk->flags,
	 0 );

	/* Test error cases
	 */
	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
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

	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_read(
	          NULL,
	          io_handle,
	          file_io_handle,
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

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_read(
	          chunk,
	          NULL,
	          file_io_handle,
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

	io_handle->chunk_size = 2;

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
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

	io_handle->chunk_size = 65536;

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
	          65536,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test bad header size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_data[ 40 ] ),
	 64 );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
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

	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_data[ 40 ] ),
	 128 );

	/* Test bad free space offset
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_data[ 48 ] ),
	 100 );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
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

	/* Test corrupted checksums and record count mismatch
	 */
	result = evtx_test_data_build_chunk(
	          chunk_data,
	          0,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	chunk_data[ 124 ] ^= 0xff;
	chunk_data[ 52 ]  ^= 0xff;

	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_data[ 16 ] ),
	 (uint64_t) 5 );

	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_data[ 24 ] ),
	 (uint64_t) 10 );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "chunk->flags",
	 (int) ( chunk->flags & LIBEVTX_CHUNK_FLAG_IS_CORRUPTED ),
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test first_event_record_number > last_event_record_number
	 */
	result = evtx_test_data_build_chunk(
	          chunk_data,
	          0,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_data[ 8 ] ),
	 (uint64_t) 10 );

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "chunk->flags",
	 (int) ( chunk->flags & LIBEVTX_CHUNK_FLAG_IS_CORRUPTED ),
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invalid chunk signature
	 */
	result = evtx_test_data_build_chunk(
	          chunk_data,
	          0,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	chunk_data[ 0 ] = 'X';

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "chunk->flags",
	 (int) ( chunk->flags & LIBEVTX_CHUNK_FLAG_IS_CORRUPTED ),
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test chunk with corrupted normal record and corrupted/0x0a recovered records
	 */
	result = evtx_test_data_build_chunk(
	          chunk_data,
	          0,
	          &first_record_offset,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Corrupt the normal record signature so reading the normal record fails
	 */
	chunk_data[ first_record_offset ] = 'X';

	/* Place a corrupted recovered record, a valid 0x0a-prefixed recovered
	 * record, and a trailing corrupted recovered record in free space
	 */
	byte_stream_copy_to_uint32_little_endian(
	 &( chunk_data[ 48 ] ),
	 free_space_offset );

	chunk_data[ free_space_offset ]     = 0x2a;
	chunk_data[ free_space_offset + 1 ] = 0x2a;
	chunk_data[ free_space_offset + 2 ] = 0x00;
	chunk_data[ free_space_offset + 3 ] = 0x00;

	chunk_data[ free_space_offset + 64 ]     = 0x2a;
	chunk_data[ free_space_offset + 65 ]     = 0x2a;
	chunk_data[ free_space_offset + 66 ]     = 0x00;
	chunk_data[ free_space_offset + 67 ]     = 0x00;
	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_data[ free_space_offset + 68 ] ),
	 (uint32_t) 40 );
	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_data[ free_space_offset + 72 ] ),
	 (uint64_t) 99 );
	chunk_data[ free_space_offset + 88 ]     = 0x0a;
	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_data[ free_space_offset + 100 ] ),
	 (uint32_t) 40 );

	chunk_data[ free_space_offset + 128 ] = 0x2a;
	chunk_data[ free_space_offset + 129 ] = 0x2a;
	chunk_data[ free_space_offset + 130 ] = 0x00;
	chunk_data[ free_space_offset + 131 ] = 0x00;

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_get_number_of_recovered_records(
	          chunk,
	          &number_of_records,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_records",
	 number_of_records,
	 (uint16_t) 2 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test zero-byte filled chunk
	 */
	memset_result = memory_set(
	                 chunk_data,
	                 0,
	                 65536 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	/* Test libevtx_chunk_read with malloc failing
	 */
	result = evtx_test_data_build_chunk(
	          chunk_data,
	          0,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	evtx_test_malloc_attempts_before_fail = 0;

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	if( evtx_test_malloc_attempts_before_fail != -1 )
	{
		evtx_test_malloc_attempts_before_fail = -1;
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
	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( chunk != NULL )
	{
		libevtx_chunk_free(
		 &chunk,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		evtx_test_close_file_io_handle(
		 &file_io_handle,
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

/* Tests the libevtx_chunk_get_record function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunk_get_record(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libevtx_chunk_t *chunk                 = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_values_t *record_values = NULL;
	uint8_t *chunk_data                    = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	chunk_data = (uint8_t *) memory_allocate(
	                          65536 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_data",
	 chunk_data );

	result = evtx_test_data_build_chunk(
	          chunk_data,
	          1,
	          NULL,
	          NULL,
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

	result = evtx_test_open_file_io_handle(
	          &file_io_handle,
	          chunk_data,
	          65536,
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

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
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
	result = libevtx_chunk_get_record(
	          chunk,
	          0,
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

	/* Test error cases
	 */
	result = libevtx_chunk_get_record(
	          NULL,
	          0,
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libevtx_chunk_get_record(
	          chunk,
	          99,
	          &record_values,
	          &error );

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
	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( chunk != NULL )
	{
		libevtx_chunk_free(
		 &chunk,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		evtx_test_close_file_io_handle(
		 &file_io_handle,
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

/* Tests the libevtx_chunk_get_recovered_record function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunk_get_recovered_record(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libcerror_error_t *error               = NULL;
	libevtx_chunk_t *chunk                 = NULL;
	libevtx_io_handle_t *io_handle         = NULL;
	libevtx_record_values_t *record_values = NULL;
	uint8_t *chunk_data                    = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	chunk_data = (uint8_t *) memory_allocate(
	                          65536 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk_data",
	 chunk_data );

	result = evtx_test_data_build_chunk(
	          chunk_data,
	          1,
	          NULL,
	          NULL,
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

	result = evtx_test_open_file_io_handle(
	          &file_io_handle,
	          chunk_data,
	          65536,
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

	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_chunk_read(
	          chunk,
	          io_handle,
	          file_io_handle,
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
	result = libevtx_chunk_get_recovered_record(
	          chunk,
	          0,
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

	/* Test error cases
	 */
	result = libevtx_chunk_get_recovered_record(
	          NULL,
	          0,
	          &record_values,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libevtx_chunk_get_recovered_record(
	          chunk,
	          99,
	          &record_values,
	          &error );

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
	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	if( chunk != NULL )
	{
		libevtx_chunk_free(
		 &chunk,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		evtx_test_close_file_io_handle(
		 &file_io_handle,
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

/* Tests the libevtx_chunk_get_number_of_records function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunk_get_number_of_records(
     void )
{
	libcerror_error_t *error     = NULL;
	libevtx_chunk_t *chunk       = NULL;
	uint16_t number_of_records   = 0;
	int number_of_records_is_set = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevtx_chunk_get_number_of_records(
	          chunk,
	          &number_of_records,
	          &error );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_records_is_set = result;

	/* Test error cases
	 */
	result = libevtx_chunk_get_number_of_records(
	          NULL,
	          &number_of_records,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( number_of_records_is_set != 0 )
	{
		result = libevtx_chunk_get_number_of_records(
		          chunk,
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
	}
	/* Clean up
	 */
	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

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
	if( chunk != NULL )
	{
		libevtx_chunk_free(
		 &chunk,
		 NULL );
	}
	return( 0 );
}

/* Tests the libevtx_chunk_get_number_of_recovered_records function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_chunk_get_number_of_recovered_records(
     void )
{
	libcerror_error_t *error               = NULL;
	libevtx_chunk_t *chunk                 = NULL;
	uint16_t number_of_recovered_records   = 0;
	int number_of_recovered_records_is_set = 0;
	int result                             = 0;

	/* Initialize test
	 */
	result = libevtx_chunk_initialize(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "chunk",
	 chunk );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libevtx_chunk_get_number_of_recovered_records(
	          chunk,
	          &number_of_recovered_records,
	          &error );

	EVTX_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_recovered_records_is_set = result;

	/* Test error cases
	 */
	result = libevtx_chunk_get_number_of_recovered_records(
	          NULL,
	          &number_of_recovered_records,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( number_of_recovered_records_is_set != 0 )
	{
		result = libevtx_chunk_get_number_of_recovered_records(
		          chunk,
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
	}
	/* Clean up
	 */
	result = libevtx_chunk_free(
	          &chunk,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "chunk",
	 chunk );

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
	if( chunk != NULL )
	{
		libevtx_chunk_free(
		 &chunk,
		 NULL );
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
	EVTX_TEST_UNREFERENCED_PARAMETER( argc )
	EVTX_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

	EVTX_TEST_RUN(
	 "libevtx_byte_stream_check_for_zero_byte_fill",
	 evtx_test_byte_stream_check_for_zero_byte_fill );

	EVTX_TEST_RUN(
	 "libevtx_checksum_calculate_little_endian_crc32",
	 evtx_test_checksum_calculate_little_endian_crc32 );

	EVTX_TEST_RUN(
	 "libevtx_checksum_calculate_little_endian_weak_crc32",
	 evtx_test_checksum_calculate_little_endian_weak_crc32 );

	EVTX_TEST_RUN(
	 "libevtx_chunk_initialize",
	 evtx_test_chunk_initialize );

	EVTX_TEST_RUN(
	 "libevtx_chunk_free",
	 evtx_test_chunk_free );

	EVTX_TEST_RUN(
	 "libevtx_chunk_read",
	 evtx_test_chunk_read );

	EVTX_TEST_RUN(
	 "libevtx_chunk_get_number_of_records",
	 evtx_test_chunk_get_number_of_records );

	EVTX_TEST_RUN(
	 "libevtx_chunk_get_record",
	 evtx_test_chunk_get_record );

	EVTX_TEST_RUN(
	 "libevtx_chunk_get_number_of_recovered_records",
	 evtx_test_chunk_get_number_of_recovered_records );

	EVTX_TEST_RUN(
	 "libevtx_chunk_get_recovered_record",
	 evtx_test_chunk_get_recovered_record );

#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}


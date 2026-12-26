/*
 * Debug functions test program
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
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_libbfio.h"
#include "evtx_test_libcerror.h"
#include "evtx_test_libevtx.h"
#include "evtx_test_macros.h"
#include "evtx_test_unused.h"

#include "../libevtx/libevtx_definitions.h"
#include "../libevtx/libevtx_debug.h"

#if defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

/* Test data
 */
uint8_t evtx_test_debug_read_offsets_data1[ 4 ] = {
	0x79, 0x42, 0xdb, 0x4c };

/* Tests the libevtx_debug_print_file_flags function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_debug_print_file_flags(
      void )
{
	/* Test invocation of function only
	 */
	libevtx_debug_print_file_flags( 0x00000000UL );
	libevtx_debug_print_file_flags( LIBEVTX_FILE_FLAG_IS_DIRTY );
	libevtx_debug_print_file_flags( LIBEVTX_FILE_FLAG_IS_FULL );
	libevtx_debug_print_file_flags(
	 LIBEVTX_FILE_FLAG_IS_DIRTY
	 | LIBEVTX_FILE_FLAG_IS_FULL );

	return( 1 );
}

/* Tests the libevtx_debug_print_value_type function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_debug_print_value_type(
      void )
{
	/* Test invocation of function only
	 */
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_NULL );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_STRING_UTF16 );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_STRING_BYTE_STREAM );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_INTEGER_8BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_UNSIGNED_INTEGER_8BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_INTEGER_16BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_UNSIGNED_INTEGER_16BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_INTEGER_32BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_UNSIGNED_INTEGER_32BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_INTEGER_64BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_UNSIGNED_INTEGER_64BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_FLOATING_POINT_32BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_FLOATING_POINT_64BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_BOOLEAN );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_BINARY_DATA );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_GUID );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_SIZE );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_FILETIME );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_SYSTEMTIME );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_NT_SECURITY_IDENTIFIER );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_HEXADECIMAL_INTEGER_32BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_HEXADECIMAL_INTEGER_64BIT );
	libevtx_debug_print_value_type( LIBEVTX_VALUE_TYPE_BINARY_XML );
	libevtx_debug_print_value_type( 0x30 );

	return( 1 );
}

/* Tests the libevtx_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_debug_print_read_offsets(
      void )
{
	uint8_t buffer[ 4 ];

	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = libevtx_debug_print_read_offsets(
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
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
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

	result = libbfio_memory_range_set(
	          file_io_handle,
	          evtx_test_debug_read_offsets_data1,
	          sizeof( evtx_test_debug_read_offsets_data1 ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer(
	              file_io_handle,
	              buffer,
	              sizeof( buffer ),
	              &error );

	EVTX_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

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
#if defined( HAVE_DEBUG_OUTPUT )
	EVTX_TEST_RUN(
	 "libevtx_debug_print_file_flags",
	 evtx_test_debug_print_file_flags );

	EVTX_TEST_RUN(
	 "libevtx_debug_print_value_type",
	 evtx_test_debug_print_value_type );

	EVTX_TEST_RUN(
	 "libevtx_debug_print_read_offsets",
	 evtx_test_debug_print_read_offsets );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
#else
	return( EXIT_SUCCESS );
#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#else
	return( EXIT_SUCCESS );
#endif /* defined( __GNUC__ ) && !defined( LIBEVTX_DLL_IMPORT ) */
}

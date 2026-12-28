/*
 * Tools resource_file type test program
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

#include "../evtxtools/resource_file.h"

/* The provider identifier of the synthetic PE resource file manifest
 */
static const uint8_t evtx_test_provider_identifier[ 16 ] = {
	0xbc, 0x3b, 0x88, 0x67, 0x92, 0xd5, 0x02, 0x4d,
	0x8e, 0x29, 0x66, 0x90, 0x7f, 0xcb, 0x07, 0xd6
};

/* An incorrect provider identifier
 */
static const uint8_t evtx_test_incorrect_provider_identifier[ 16 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* Tests the resource_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	resource_file_t *resource_file  = NULL;
	int result                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_free(
	          &resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "resource_file",
	 resource_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = resource_file_initialize(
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

	resource_file = (resource_file_t *) 0x12345678UL;

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
	          &error );

	resource_file = NULL;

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
		/* Test resource_file_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_initialize(
		          &resource_file,
		          0x00000409UL,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( resource_file != NULL )
			{
				resource_file_free(
				 &resource_file,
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
			 "resource_file",
			 resource_file );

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
		/* Test resource_file_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = resource_file_initialize(
		          &resource_file,
		          0x00000409UL,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( resource_file != NULL )
			{
				resource_file_free(
				 &resource_file,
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
			 "resource_file",
			 resource_file );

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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_free(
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

/* Tests the resource_file_open function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_open(
     void )
{
	libcerror_error_t *error       = NULL;
	resource_file_t *resource_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = resource_file_open(
	          NULL,
	          _SYSTEM_STRING( "non_existing_resource_file" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "non_existing_resource_file" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = resource_file_free(
	          &resource_file,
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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_close function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_close(
     void )
{
	libcerror_error_t *error       = NULL;
	resource_file_t *resource_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = resource_file_close(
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_close(
	          resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_set_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_set_name(
     void )
{
	libcerror_error_t *error       = NULL;
	resource_file_t *resource_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = resource_file_set_name(
	          NULL,
	          _SYSTEM_STRING( "test_message_file" ),
	          17,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_set_name(
	          resource_file,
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

	result = resource_file_set_name(
	          resource_file,
	          _SYSTEM_STRING( "test_message_file" ),
	          17,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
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
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the resource_file_get_message_table_resource function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_message_table_resource(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_table_resource(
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

/* Tests the resource_file_get_message_string_from_cache function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_message_string_from_cache(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_string_from_cache(
	          NULL,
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

/* Tests the resource_file_get_message_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_message_string(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_message_string(
	          NULL,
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

/* Tests the resource_file_get_mui_resource function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_mui_resource(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_mui_resource(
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

/* Tests the resource_file_get_mui_file_type function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_mui_file_type(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_mui_file_type(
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

/* Tests the resource_file_get_wevt_manifest function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_wevt_manifest(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_wevt_manifest(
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

/* Tests the resource_file_get_provider function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_provider(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_provider(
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

/* Tests the resource_file_get_event function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_event(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_event(
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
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

/* Tests the resource_file_get_template_definition function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_template_definition(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_template_definition(
	          NULL,
	          NULL,
	          0,
	          0x00000000UL,
	          NULL,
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

/* Tests the resource_file_get_event_message_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_get_event_message_identifier(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = resource_file_get_event_message_identifier(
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

/* Tests the resource file functions with a synthetic PE resource file
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_resource_file_pe_file(
     void )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error                 = NULL;
	resource_file_t *resource_file           = NULL;
	message_string_t *message_string         = NULL;
	libfwevt_manifest_t *wevt_manifest       = NULL;
	libfwevt_provider_t *provider            = NULL;
	libfwevt_event_t *event                  = NULL;
	libfwevt_template_t *template_definition = NULL;
	libwrc_mui_resource_t *mui_resource      = NULL;
	uint8_t *pe_file_data                    = NULL;
	FILE *file_stream                        = NULL;
	size_t pe_file_data_size                 = 0;
	size_t fwrite_count                      = 0;
	uint32_t event_identifier                = 0;
	uint32_t message_identifier              = 0;
	uint32_t mui_file_type                   = 0;
	int fclose_result                        = 0;
	int number_of_events                     = 0;
	int number_of_providers                  = 0;
	int result                               = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 64;
	int test_number                          = 0;
#endif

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
	               "evtx_test_tools_resource_file_pe.dll",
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

	result = resource_file_initialize(
	          &resource_file,
	          0x00000409UL,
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

	result = resource_file_open(
	          resource_file,
	          _SYSTEM_STRING( "evtx_test_tools_resource_file_pe.dll" ),
	          &error );

	if( error != NULL )
	{
		libcerror_error_backtrace_fprint( error, stderr );
	}
	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_message_string(
	          resource_file,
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

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "message_string->identifier",
	 message_string->identifier,
	 (uint32_t) 0x00000001 );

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
	message_string = NULL;

	result = resource_file_get_message_string(
	          resource_file,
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

	/* Test retrieving the WEVT manifest
	 */
	result = resource_file_get_wevt_manifest(
	          resource_file,
	          &wevt_manifest,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "wevt_manifest",
	 wevt_manifest );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_manifest_get_number_of_providers(
	          wevt_manifest,
	          &number_of_providers,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "number_of_providers",
	 number_of_providers,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_manifest_get_provider_by_index(
	          wevt_manifest,
	          0,
	          &provider,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "provider",
	 provider );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_provider_get_identifier(
	          provider,
	          guid_data,
	          16,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_compare(
	     guid_data,
	     evtx_test_provider_identifier,
	     16 ) != 0 )
	{
		EVTX_TEST_ASSERT_EQUAL_INT(
		 "provider identifier",
		 0,
		 1 );
	}
	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_provider_get_number_of_events(
	          provider,
	          &number_of_events,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "number_of_events",
	 number_of_events,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_provider_get_event_by_index(
	          provider,
	          0,
	          &event,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event",
	 event );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_event_get_identifier(
	          event,
	          &event_identifier,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "event_identifier",
	 event_identifier,
	 (uint32_t) 0x00000001 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_event_get_message_identifier(
	          event,
	          &message_identifier,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "message_identifier",
	 message_identifier,
	 (uint32_t) 0xb0010001 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_event_free(
	          &event,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "event",
	 event );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_provider_free(
	          &provider,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "provider",
	 provider );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfwevt_manifest_free(
	          &wevt_manifest,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "wevt_manifest",
	 wevt_manifest );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving the provider and event by identifier
	 */
	result = resource_file_get_provider(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          &provider,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "provider",
	 provider );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_provider(
	          resource_file,
	          evtx_test_incorrect_provider_identifier,
	          16,
	          &provider,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_event(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          (uint32_t) 0x00000001,
	          &provider,
	          &event,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "provider",
	 provider );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event",
	 event );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_event(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          (uint32_t) 0xffffffff,
	          &provider,
	          &event,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_get_template_definition(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          (uint32_t) 0x00000001,
	          &provider,
	          &event,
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

	result = resource_file_get_event_message_identifier(
	          resource_file,
	          evtx_test_provider_identifier,
	          16,
	          (uint32_t) 0x00000001,
	          &message_identifier,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "message_identifier",
	 message_identifier,
	 (uint32_t) 0xb0010001 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving the MUI resource
	 */
	result = resource_file_get_mui_resource(
	          resource_file,
	          &mui_resource,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "mui_resource",
	 mui_resource );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_mui_resource_free(
	          &mui_resource,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "mui_resource",
	 mui_resource );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test retrieving the MUI file type
	 */
	result = resource_file_get_mui_file_type(
	          resource_file,
	          &mui_file_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_EQUAL_UINT32(
	 "mui_file_type",
	 mui_file_type,
	 (uint32_t) 0x00000001 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_EVTX_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test resource_file_get_wevt_manifest with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_wevt_manifest(
		          resource_file,
		          &wevt_manifest,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( wevt_manifest != NULL )
			{
				libfwevt_manifest_free(
				 &wevt_manifest,
				 NULL );
			}
		}
		if( result != -1 )
		{
			if( wevt_manifest != NULL )
			{
				libfwevt_manifest_free(
				 &wevt_manifest,
				 NULL );
			}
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
		/* Test resource_file_get_mui_resource with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_mui_resource(
		          resource_file,
		          &mui_resource,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( mui_resource != NULL )
			{
				libwrc_mui_resource_free(
				 &mui_resource,
				 NULL );
			}
		}
		if( result != -1 )
		{
			if( mui_resource != NULL )
			{
				libwrc_mui_resource_free(
				 &mui_resource,
				 NULL );
			}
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
		/* Test resource_file_get_provider with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_provider(
		          resource_file,
		          evtx_test_provider_identifier,
		          sizeof( evtx_test_provider_identifier ),
		          &provider,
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
		/* Test resource_file_get_event with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_event(
		          resource_file,
		          evtx_test_provider_identifier,
		          sizeof( evtx_test_provider_identifier ),
		          (uint32_t) 0x00000001,
		          &provider,
		          &event,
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
		/* Test resource_file_get_template_definition with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_template_definition(
		          resource_file,
		          evtx_test_provider_identifier,
		          sizeof( evtx_test_provider_identifier ),
		          (uint32_t) 0x00000001,
		          &provider,
		          &event,
		          &template_definition,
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
		/* Test resource_file_get_event_message_identifier with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = resource_file_get_event_message_identifier(
		          resource_file,
		          evtx_test_provider_identifier,
		          sizeof( evtx_test_provider_identifier ),
		          (uint32_t) 0x00000001,
		          &message_identifier,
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

	result = resource_file_close(
	          resource_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = resource_file_free(
	          &resource_file,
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
	if( mui_resource != NULL )
	{
		libwrc_mui_resource_free(
		 &mui_resource,
		 NULL );
	}
	if( wevt_manifest != NULL )
	{
		libfwevt_manifest_free(
		 &wevt_manifest,
		 NULL );
	}
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( pe_file_data != NULL )
	{
		memory_free(
		 pe_file_data );
	}
	if( resource_file != NULL )
	{
		resource_file_free(
		 &resource_file,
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
	 "resource_file_initialize",
	 evtx_test_tools_resource_file_initialize );

	EVTX_TEST_RUN(
	 "resource_file_free",
	 evtx_test_tools_resource_file_free );

	EVTX_TEST_RUN(
	 "open",
	 evtx_test_tools_resource_file_open );

	EVTX_TEST_RUN(
	 "close",
	 evtx_test_tools_resource_file_close );

	EVTX_TEST_RUN(
	 "set_name",
	 evtx_test_tools_resource_file_set_name );

	EVTX_TEST_RUN(
	 "get_message_table_resource",
	 evtx_test_tools_resource_file_get_message_table_resource );

	EVTX_TEST_RUN(
	 "get_message_string_from_cache",
	 evtx_test_tools_resource_file_get_message_string_from_cache );

	EVTX_TEST_RUN(
	 "get_message_string",
	 evtx_test_tools_resource_file_get_message_string );

	EVTX_TEST_RUN(
	 "get_mui_resource",
	 evtx_test_tools_resource_file_get_mui_resource );

	EVTX_TEST_RUN(
	 "get_mui_file_type",
	 evtx_test_tools_resource_file_get_mui_file_type );

	EVTX_TEST_RUN(
	 "get_wevt_manifest",
	 evtx_test_tools_resource_file_get_wevt_manifest );

	EVTX_TEST_RUN(
	 "get_provider",
	 evtx_test_tools_resource_file_get_provider );

	EVTX_TEST_RUN(
	 "get_event",
	 evtx_test_tools_resource_file_get_event );

	EVTX_TEST_RUN(
	 "get_template_definition",
	 evtx_test_tools_resource_file_get_template_definition );

	EVTX_TEST_RUN(
	 "get_event_message_identifier",
	 evtx_test_tools_resource_file_get_event_message_identifier );

	EVTX_TEST_RUN(
	 "pe_file",
	 evtx_test_tools_resource_file_pe_file );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}


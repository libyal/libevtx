/*
 * Tools export_handle type test program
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
#include <memory.h>
#include <system_string.h>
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

#include "../evtxtools/evtxinput.h"
#include "../evtxtools/export_handle.h"
#include "../evtxtools/message_handle.h"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_initialize(
      void )
{
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	int result                      = 0;

#if defined( HAVE_EVTX_TEST_MEMORY )
	int number_of_malloc_fail_tests = 15;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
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

	export_handle   = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle   = NULL;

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
		/* Test export_handle_initialize with malloc failing
		 */
		evtx_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( evtx_test_malloc_attempts_before_fail != -1 )
		{
			evtx_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
		/* Test export_handle_initialize with memset failing
		 */
		evtx_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( evtx_test_memset_attempts_before_fail != -1 )
		{
			evtx_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_free(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_free(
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_signal_abort(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_signal_abort(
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
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_signal_abort(
	          export_handle,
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_get_event_log_key_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_get_event_log_key_name(
      void )
{
	const char *event_log_key_name  = NULL;
	int result                      = 0;

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_APPLICATION );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Application",
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_INTERNET_EXPLORER );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Internet Explorer",
	          17 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_SECURITY );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Security",
	          8 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_SYSTEM );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "System",
	          6 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_DFS_REPLICATION );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "DFS Replication",
	          14 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_HARDWARE_EVENTS );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Hardware Events",
	          15 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_KEY_MANAGEMENT_SERVICE );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Key Management Service",
	          23 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_MEDIA_CENTER );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Media Center",
	          12 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTXTOOLS_EVENT_LOG_TYPE_UNKNOWN );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "(Unknown)",
	          9 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the export_handle_get_event_level function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_get_event_level(
      void )
{
	const char *event_level_name = NULL;
	int result                   = 0;

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_CRITICAL );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Critical",
	          8 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_ERROR );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Error",
	          5 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_WARNING );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Warning",
	          7 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_INFORMATION );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Information",
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   LIBEVTX_EVENT_LEVEL_VERBOSE );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Verbose",
	          7 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   0 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "Information",
	          11 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_level_name = export_handle_get_event_level(
	                   (uint8_t) 0xff );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "event_level_name",
	 event_level_name );

	result = memory_compare(
	          event_level_name,
	          "(Unknown)",
	          9 );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the export_handle_set_export_mode function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_export_mode(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_mode(
	          NULL,
	          _SYSTEM_STRING( "items" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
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
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "items" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "recovered" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_ascii_codepage(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_ascii_codepage(
	          export_handle,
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
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_preferred_language_identifier function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_preferred_language_identifier(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_preferred_language_identifier(
	          NULL,
	          _SYSTEM_STRING( "1033" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_preferred_language_identifier(
	          export_handle,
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
	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "1033" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with unsupported values
	 */
	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "4294967296" ),
	          &error );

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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_event_log_type function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_event_log_type(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_event_log_type(
	          NULL,
	          _SYSTEM_STRING( "system" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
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
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "system" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "security" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "application" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_event_log_type_from_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_event_log_type_from_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_event_log_type_from_filename(
	          NULL,
	          _SYSTEM_STRING( "System.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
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
	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "System.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "Security.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "Application.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "unsupported.evtx" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_software_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_software_registry_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_software_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "SOFTWARE" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_software_registry_filename(
	          export_handle,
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
	result = export_handle_set_software_registry_filename(
	          export_handle,
	          _SYSTEM_STRING( "SOFTWARE" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_system_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_system_registry_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_system_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "SYSTEM" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_system_registry_filename(
	          export_handle,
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
	result = export_handle_set_system_registry_filename(
	          export_handle,
	          _SYSTEM_STRING( "SYSTEM" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_registry_directory_name function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_registry_directory_name(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_registry_directory_name(
	          NULL,
	          _SYSTEM_STRING( "registry" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_registry_directory_name(
	          export_handle,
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
	result = export_handle_set_registry_directory_name(
	          export_handle,
	          _SYSTEM_STRING( "registry" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_resource_files_path function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_resource_files_path(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_resource_files_path(
	          NULL,
	          _SYSTEM_STRING( "resources" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_resource_files_path(
	          export_handle,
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
	result = export_handle_set_resource_files_path(
	          export_handle,
	          _SYSTEM_STRING( "resources" ),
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_open_input(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "non_existing_input.evtx" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "non_existing_input.evtx" ),
	          &error );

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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_close_input function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_close_input(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_close_input(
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
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close_input(
	          export_handle,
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the evtxtools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_copy_from_64_bit_in_decimal(
      void )
{
	libcerror_error_t *error    = NULL;
	uint64_t value_64bit        = 0;
	int result                  = 0;

	/* Test error cases
	 */
	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          0,
	          &value_64bit,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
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

	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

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
	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
	          &value_64bit,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 123 );

	/* Test error cases with unsupported values
	 */
	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "unsupported" ),
	          10,
	          &value_64bit,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = evtxtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012345" ),
	          26,
	          &value_64bit,
	          &error );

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

/* Tests the export_handle_print_message function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_print_message(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	message_string_t *message_string = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_print_message(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_message(
	          export_handle,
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

	result = message_string_initialize(
	          &message_string,
	          0x00000001UL,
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

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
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

	result = message_string_free(
	          &message_string,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "message_string",
	 message_string );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_print_message_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_print_message_string(
      void )
{
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	system_character_t string[ 8 ]  = {
		'\r', '\r', '\r', '\r', 0, 0, 0, 0 };
	system_character_t last_character = 0;
	size_t string_index               = 0;
	int result                        = 0;

	/* Test error cases
	 */
	result = export_handle_print_message_string(
	          NULL,
	          string,
	          4,
	          &string_index,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_message_string(
	          export_handle,
	          NULL,
	          4,
	          &string_index,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          NULL,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          &string_index,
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
	string_index = 0;

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          &string_index,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "string_index",
	 string_index,
	 (size_t) 4 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_print_value_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_print_value_string(
      void )
{
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	system_character_t string[ 8 ]  = {
		'\r', '\r', '\r', '\r', 0, 0, 0, 0 };
	system_character_t last_character = 0;
	int result                        = 0;

	/* Test error cases
	 */
	result = export_handle_print_value_string(
	          NULL,
	          NULL,
	          0,
	          string,
	          4,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          NULL,
	          4,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          string,
	          4,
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
	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          string,
	          4,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_recovered_records function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_recovered_records(
      void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	libevtx_file_t *file           = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_recovered_records(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_recovered_records(
	          export_handle,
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

	/* Test regular cases
	 */
	result = libevtx_file_initialize(
	          &file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_recovered_records(
	          export_handle,
	          file,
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

	result = libevtx_file_free(
	          &file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( file != NULL )
	{
		libevtx_file_free(
		 &file,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests exporting a synthetic EVTX file, records, messages, and value strings
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_file_and_messages(
     void )
{
	system_character_t format_string[ 96 ];
	system_character_t value_string[ 64 ];

	const system_character_t *temp_filename = _SYSTEM_STRING( "evtx_test_export_handle.evtx" );
	const system_character_t *log_filename  = _SYSTEM_STRING( "evtx_test_export_handle.log" );
	uint8_t *synthetic_data                 = NULL;
	FILE *file_stream                       = NULL;
	FILE *notify_stream                     = NULL;
	export_handle_t *export_handle          = NULL;
	libcerror_error_t *error                = NULL;
	libevtx_record_t *record                = NULL;
	log_handle_t *log_handle                = NULL;
	message_string_t *message_string        = NULL;
	size_t string_index                     = 0;
	size_t synthetic_data_size              = 4096 + 65536;
	system_character_t last_character       = 0;
	int result                              = 0;

	/* Write synthetic EVTX file
	 */
	synthetic_data = memory_allocate( synthetic_data_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "synthetic_data",
	 synthetic_data );

	result = evtx_test_data_build_file_header(
	          synthetic_data,
	          0,
	          0,
	          1,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = evtx_test_data_build_chunk(
	          &( synthetic_data[ 4096 ] ),
	          1,
	          NULL,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = fopen(
	               "evtx_test_export_handle.evtx",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite(
	 synthetic_data,
	 1,
	 synthetic_data_size,
	 file_stream );

	fclose(
	 file_stream );

	file_stream = NULL;

	memory_free(
	 synthetic_data );

	synthetic_data = NULL;

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = notify_stream;

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_open(
	          log_handle,
	          log_filename,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_handle_export_file error cases
	 */
	result = export_handle_export_file(
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_records error cases
	 */
	result = export_handle_export_records(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_records(
	          export_handle,
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record error cases
	 */
	result = export_handle_export_record(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_record(
	          export_handle,
	          NULL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record_event_message error cases
	 */
	result = export_handle_export_record_event_message(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "LoadPerf" ),
	          8,
	          NULL,
	          0,
	          0x400003e8UL,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open input EVTX file and export in ALL, ITEMS, and RECOVERED modes
	 */
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "system" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open_input(
	          export_handle,
	          temp_filename,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_ITEMS;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_RECOVERED;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_ALL;

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise export_handle_print_message_string with all escape sequences
	 */
	if( system_string_copy(
	     format_string,
	     _SYSTEM_STRING( "A%r% %!%.%b%n%tB\r\n\nC%1" ),
	     23 ) == NULL )
	{
		goto on_error;
	}
	string_index   = 0;
	last_character = 0;

	result = export_handle_print_message_string(
	          export_handle,
	          format_string,
	          22,
	          &string_index,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise export_handle_print_value_string with %%, %0, and parameter overflow
	 */
	if( system_string_copy(
	     value_string,
	     _SYSTEM_STRING( "V%%x %%12%0tail" ),
	     16 ) == NULL )
	{
		goto on_error;
	}
	last_character = 0;

	result = export_handle_print_value_string(
	          export_handle,
	          _SYSTEM_STRING( "no-such.dll" ),
	          11,
	          value_string,
	          15,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          value_string,
	          15,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( system_string_copy(
	     value_string,
	     _SYSTEM_STRING( "%%99999999999" ),
	     14 ) == NULL )
	{
		goto on_error;
	}
	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          value_string,
	          13,
	          &last_character,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Exercise export_handle_print_message with a real record and format specifiers
	 */
	result = libevtx_file_get_record_by_index(
	          export_handle->input_file,
	          0,
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_string_initialize(
	          &message_string,
	          1,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	message_string->string_size = 35;
	message_string->string      = system_string_allocate(
	                               message_string->string_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "message_string->string",
	 message_string->string );

	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "M %% %1 %2!s! %12 %r%b%n%t\r\n\n%0end" ),
	     35 ) == NULL )
	{
		goto on_error;
	}
	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unsupported conversion specifier (%z)
	 */
	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "Bad %z" ),
	     7 ) == NULL )
	{
		goto on_error;
	}
	message_string->string_size = 7;

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unsupported format specifier (!d!)
	 */
	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "Bad %1!d!x" ),
	     11 ) == NULL )
	{
		goto on_error;
	}
	message_string->string_size = 11;

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = message_string_free(
	          &message_string,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevtx_record_free(
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_close(
	          log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "evtx_test_export_handle.evtx" );
	remove(
	 "evtx_test_export_handle.log" );

	return( 1 );

on_error:
	if( synthetic_data != NULL )
	{
		memory_free(
		 synthetic_data );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	remove(
	 "evtx_test_export_handle.evtx" );
	remove(
	 "evtx_test_export_handle.log" );

	return( 0 );
}

/* Tests the export_handle_export_record_event_message function with the registry open
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_event_message_with_registry(
     void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	libevtx_file_t *evtx_file        = NULL;
	libevtx_record_t *record         = NULL;
	uint8_t *synthetic_data           = NULL;
	uint8_t *registry_file_data       = NULL;
	FILE *file_stream                = NULL;
	FILE *notify_stream              = NULL;
	FILE *registry_file_stream        = NULL;
	size_t synthetic_data_size        = 4096 + 65536;
	size_t fwrite_count               = 0;
	size_t registry_file_data_size    = 0;
	size_t registry_fwrite_count      = 0;
	int fclose_result                = 0;
	int registry_fclose_result        = 0;
	int result                       = 0;

	/* Build a synthetic EVTX file
	 */
	synthetic_data = memory_allocate(
	                  synthetic_data_size );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "synthetic_data",
	 synthetic_data );

	result = evtx_test_data_build_file_header(
	          synthetic_data,
	          0,
	          0,
	          1,
	          0,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtx_test_data_build_chunk(
	          &( synthetic_data[ 4096 ] ),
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

	file_stream = fopen(
	               "evtx_test_tools_export_handle_registry.evtx",
	               "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite_count = fwrite(
	                synthetic_data,
	                1,
	                synthetic_data_size,
	                file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "fwrite_count",
	 fwrite_count,
	 synthetic_data_size );

	fclose_result = fclose(
	                 file_stream );

	file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "fclose_result",
	 fclose_result,
	 0 );

	memory_free(
	 synthetic_data );

	synthetic_data = NULL;

	notify_stream = tmpfile();

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	export_handle->notify_stream = notify_stream;

	/* Write the synthetic registry file
	 */
	registry_file_data = evtx_test_data_generate_registry_file(
	                      &registry_file_data_size,
	                      &error );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file_data",
	 registry_file_data );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	registry_file_stream = fopen(
	                        "evtx_test_tools_export_handle_registry.hive",
	                        "wb" );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file_stream",
	 registry_file_stream );

	registry_fwrite_count = fwrite(
	                         registry_file_data,
	                         1,
	                         registry_file_data_size,
	                         registry_file_stream );

	EVTX_TEST_ASSERT_EQUAL_SIZE(
	 "registry_fwrite_count",
	 registry_fwrite_count,
	 registry_file_data_size );

	registry_fclose_result = fclose(
	                          registry_file_stream );

	registry_file_stream = NULL;

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "registry_fclose_result",
	 registry_fclose_result,
	 0 );

	memory_free(
	 registry_file_data );

	registry_file_data = NULL;

	result = message_handle_set_software_registry_filename(
	          export_handle->message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_export_handle_registry.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_set_system_registry_filename(
	          export_handle->message_handle,
	          _SYSTEM_STRING( "evtx_test_tools_export_handle_registry.hive" ),
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_open_input(
	          export_handle->message_handle,
	          "System",
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Open the synthetic EVTX file and retrieve a record
	 */
	result = libevtx_file_initialize(
	          &evtx_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "evtx_file",
	 evtx_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_file_open(
	          evtx_file,
	          "evtx_test_tools_export_handle_registry.evtx",
	          LIBEVTX_OPEN_READ,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "evtx_file",
	 evtx_file );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_file_get_record_by_index(
	          evtx_file,
	          0,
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

	/* Test exporting the event message with the registry open; the message
	 * file names refer to resource files that are not available, so the
	 * export fails
	 */
	result = export_handle_export_record_event_message(
	          export_handle,
	          record,
	          _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ),
	          system_string_length(
	           _SYSTEM_STRING( "{11111111-1111-1111-1111-111111111111}" ) ),
	          _SYSTEM_STRING( "TestEventSource1" ),
	          system_string_length(
	           _SYSTEM_STRING( "TestEventSource1" ) ),
	          0x400003e8UL,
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

	result = libevtx_record_free(
	          &record,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_file_close(
	          evtx_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevtx_file_free(
	          &evtx_file,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = message_handle_close_input(
	          export_handle->message_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fclose(
	 notify_stream );

	remove(
	 "evtx_test_tools_export_handle_registry.evtx" );

	remove(
	 "evtx_test_tools_export_handle_registry.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( synthetic_data != NULL )
	{
		memory_free(
		 synthetic_data );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( record != NULL )
	{
		libevtx_record_free(
		 &record,
		 NULL );
	}
	if( evtx_file != NULL )
	{
		libevtx_file_close(
		 evtx_file,
		 NULL );

		libevtx_file_free(
		 &evtx_file,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	remove(
	 "evtx_test_tools_export_handle_registry.evtx" );

	remove(
	 "evtx_test_tools_export_handle_registry.hive" );

	return( 0 );
}

/* Tests the export_handle_guid_string_copy_to_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_guid_string_copy_to_byte_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_guid_string_copy_to_byte_stream(
	          NULL,
	          NULL,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the export_handle_resource_file_get_template_definition function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_resource_file_get_template_definition(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_resource_file_get_template_definition(
	          NULL,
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

/* Tests the export_handle_export_record_text function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_text(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_export_record_text(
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

/* Tests the export_handle_export_record_xml function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_export_record_xml(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_export_record_xml(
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

/* Tests the export_handle_print_string function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_print_string(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_print_string(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the export_handle_set_export_format function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_export_handle_set_export_format(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_format(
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
	 "export_handle_initialize",
	 evtx_test_tools_export_handle_initialize );

	EVTX_TEST_RUN(
	 "export_handle_free",
	 evtx_test_tools_export_handle_free );

	EVTX_TEST_RUN(
	 "export_handle_signal_abort",
	 evtx_test_tools_export_handle_signal_abort );

	EVTX_TEST_RUN(
	 "export_handle_get_event_log_key_name",
	 evtx_test_tools_export_handle_get_event_log_key_name );

	EVTX_TEST_RUN(
	 "export_handle_get_event_level",
	 evtx_test_tools_export_handle_get_event_level );

	EVTX_TEST_RUN(
	 "evtxtools_system_string_copy_from_64_bit_in_decimal",
	 evtx_test_tools_export_handle_copy_from_64_bit_in_decimal );

	EVTX_TEST_RUN(
	 "export_handle_set_export_mode",
	 evtx_test_tools_export_handle_set_export_mode );

	EVTX_TEST_RUN(
	 "export_handle_set_ascii_codepage",
	 evtx_test_tools_export_handle_set_ascii_codepage );

	EVTX_TEST_RUN(
	 "export_handle_set_preferred_language_identifier",
	 evtx_test_tools_export_handle_set_preferred_language_identifier );

	EVTX_TEST_RUN(
	 "export_handle_set_event_log_type",
	 evtx_test_tools_export_handle_set_event_log_type );

	EVTX_TEST_RUN(
	 "export_handle_set_event_log_type_from_filename",
	 evtx_test_tools_export_handle_set_event_log_type_from_filename );

	EVTX_TEST_RUN(
	 "export_handle_set_software_registry_filename",
	 evtx_test_tools_export_handle_set_software_registry_filename );

	EVTX_TEST_RUN(
	 "export_handle_set_system_registry_filename",
	 evtx_test_tools_export_handle_set_system_registry_filename );

	EVTX_TEST_RUN(
	 "export_handle_set_registry_directory_name",
	 evtx_test_tools_export_handle_set_registry_directory_name );

	EVTX_TEST_RUN(
	 "export_handle_set_resource_files_path",
	 evtx_test_tools_export_handle_set_resource_files_path );

	EVTX_TEST_RUN(
	 "export_handle_open_input",
	 evtx_test_tools_export_handle_open_input );

	EVTX_TEST_RUN(
	 "export_handle_close_input",
	 evtx_test_tools_export_handle_close_input );

	EVTX_TEST_RUN(
	 "export_handle_print_message",
	 evtx_test_tools_export_handle_print_message );

	EVTX_TEST_RUN(
	 "export_handle_print_message_string",
	 evtx_test_tools_export_handle_print_message_string );

	EVTX_TEST_RUN(
	 "export_handle_print_value_string",
	 evtx_test_tools_export_handle_print_value_string );

	EVTX_TEST_RUN(
	 "export_handle_export_recovered_records",
	 evtx_test_tools_export_handle_export_recovered_records );

	EVTX_TEST_RUN(
	 "export_handle_export_file_and_messages",
	 evtx_test_tools_export_handle_export_file_and_messages );

	EVTX_TEST_RUN(
	 "export_handle_export_record_event_message_with_registry",
	 evtx_test_tools_export_handle_export_record_event_message_with_registry );

	EVTX_TEST_RUN(
	 "export_handle_guid_string_copy_to_byte_stream",
	 evtx_test_tools_export_handle_guid_string_copy_to_byte_stream );

	EVTX_TEST_RUN(
	 "export_handle_resource_file_get_template_definition",
	 evtx_test_tools_export_handle_resource_file_get_template_definition );

	EVTX_TEST_RUN(
	 "export_handle_export_record_text",
	 evtx_test_tools_export_handle_export_record_text );

	EVTX_TEST_RUN(
	 "export_handle_export_record_xml",
	 evtx_test_tools_export_handle_export_record_xml );

	EVTX_TEST_RUN(
	 "export_handle_print_string",
	 evtx_test_tools_export_handle_print_string );

	EVTX_TEST_RUN(
	 "export_handle_set_export_format",
	 evtx_test_tools_export_handle_set_export_format );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

/*
 * Tools evtxinput functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evtx_test_libcerror.h"
#include "evtx_test_macros.h"
#include "evtx_test_unused.h"

#include "../evtxtools/evtxinput.h"

/* Tests the evtxinput_determine_event_log_type function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_evtxinput_determine_event_log_type(
      void )
{
	libcerror_error_t *error  = NULL;
	int event_log_type        = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = evtxinput_determine_event_log_type(
	          NULL,
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = evtxinput_determine_event_log_type(
	          _SYSTEM_STRING( "system" ),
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
	result = evtxinput_determine_event_log_type(
	          _SYSTEM_STRING( "system" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_SYSTEM );

	result = evtxinput_determine_event_log_type(
	          _SYSTEM_STRING( "SYSTEM" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_SYSTEM );

	result = evtxinput_determine_event_log_type(
	          _SYSTEM_STRING( "security" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_SECURITY );

	result = evtxinput_determine_event_log_type(
	          _SYSTEM_STRING( "application" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_APPLICATION );

	/* Test unsupported values
	 */
	result = evtxinput_determine_event_log_type(
	          _SYSTEM_STRING( "unknown" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtxinput_determine_event_log_type(
	          _SYSTEM_STRING( "" ),
	          &event_log_type,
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

/* Tests the evtxinput_determine_event_log_type_from_filename function
 * Returns 1 if successful or 0 if not
 */
int evtx_test_tools_evtxinput_determine_event_log_type_from_filename(
      void )
{
	libcerror_error_t *error  = NULL;
	int event_log_type        = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = evtxinput_determine_event_log_type_from_filename(
	          NULL,
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVTX_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "System.evtx" ),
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
	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "System.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_SYSTEM );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "Application.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_APPLICATION );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "Security.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_SECURITY );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "Internet Explorer.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_INTERNET_EXPLORER );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "Media Center.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_MEDIA_CENTER );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "HardwareEvents.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_HARDWARE_EVENTS );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "DFS Replication.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_DFS_REPLICATION );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "Key Management Service.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_KEY_MANAGEMENT_SERVICE );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "system.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "event_log_type",
	 event_log_type,
	 EVTXTOOLS_EVENT_LOG_TYPE_SYSTEM );

	/* Test unsupported values
	 */
	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "foo.evtx" ),
	          &event_log_type,
	          &error );

	EVTX_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVTX_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = evtxinput_determine_event_log_type_from_filename(
	          _SYSTEM_STRING( "" ),
	          &event_log_type,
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
	 "evtxinput_determine_event_log_type",
	 evtx_test_tools_evtxinput_determine_event_log_type );

	EVTX_TEST_RUN(
	 "evtxinput_determine_event_log_type_from_filename",
	 evtx_test_tools_evtxinput_determine_event_log_type_from_filename );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

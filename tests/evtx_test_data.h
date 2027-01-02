/*
 * Synthetic EVTX test data helpers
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

#if !defined( _EVTX_TEST_DATA_H )
#define _EVTX_TEST_DATA_H

#include <common.h>
#include <types.h>

#include "evtx_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* Record payload modes for evtx_test_data_build_record
 */
enum EVTX_TEST_RECORD_MODES
{
	EVTX_TEST_RECORD_MODE_FULL				= 0,
	EVTX_TEST_RECORD_MODE_MINIMAL				= 1,
	EVTX_TEST_RECORD_MODE_USER_DATA				= 2,
	EVTX_TEST_RECORD_MODE_PROCESSING_ERROR			= 3,
	EVTX_TEST_RECORD_MODE_INVALID_SECURITY_IDENTIFIER	= 4,
	EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS			= 5,
	EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS_UNTERMINATED	= 6,
	EVTX_TEST_RECORD_MODE_EMPTY_ATTR_AND_BINARY		= 7,
	EVTX_TEST_RECORD_MODE_MISSING_ATTRIBUTES		= 8,
	EVTX_TEST_RECORD_MODE_TEMPLATE_MATCH			= 9,
	EVTX_TEST_RECORD_MODE_EXCESSIVE_STRINGS			= 10
};

extern const uint8_t evtx_test_template_definition_data1[ 268 ];

int evtx_test_data_build_record(
     uint8_t *chunk_buffer,
     size_t chunk_buffer_size,
     size_t record_offset,
     uint64_t record_identifier,
     uint64_t written_time,
     int mode,
     size_t *record_size,
     libcerror_error_t **error );

int evtx_test_data_build_file_header(
     uint8_t *header_buffer,
     uint64_t first_chunk_number,
     uint64_t last_chunk_number,
     uint32_t number_of_chunks,
     uint32_t file_flags,
     libcerror_error_t **error );

int evtx_test_data_build_chunk(
     uint8_t *chunk_buffer,
     int include_recovered_record,
     size_t *first_record_offset,
     size_t *recovered_record_offset,
     libcerror_error_t **error );

uint8_t *evtx_test_data_generate_registry_file(
          size_t *file_size,
          libcerror_error_t **error );

uint8_t *evtx_test_data_generate_registry_file_variant(
          size_t *file_size,
          libcerror_error_t **error );

uint8_t *evtx_test_data_generate_pe_file(
          size_t *file_size,
          libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _EVTX_TEST_DATA_H ) */

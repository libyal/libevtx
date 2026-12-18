/*
 * Synthetic EVTX test data helpers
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
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#include "evtx_test_data.h"
#include "evtx_test_libcerror.h"

typedef struct evtx_test_bxml evtx_test_bxml_t;

struct evtx_test_bxml
{
	/* The buffer
	 */
	uint8_t *buffer;

	/* The buffer capacity
	 */
	size_t capacity;

	/* The current offset
	 */
	size_t offset;
};

const uint8_t evtx_test_template_definition_data1[ 268 ] = {
	0x54, 0x45, 0x4d, 0x50, 0x0c, 0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0xc4, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xd8, 0x35, 0x02, 0x92, 0x3f, 0x4d, 0x1d, 0x56,
	0x53, 0xb7, 0xb5, 0x2e, 0xd9, 0xb4, 0x7a, 0x5a, 0x0f, 0x01, 0x01, 0x00, 0x01, 0xff, 0xff, 0x90,
	0x00, 0x00, 0x00, 0x44, 0x82, 0x09, 0x00, 0x45, 0x00, 0x76, 0x00, 0x65, 0x00, 0x6e, 0x00, 0x74,
	0x00, 0x44, 0x00, 0x61, 0x00, 0x74, 0x00, 0x61, 0x00, 0x00, 0x00, 0x02, 0x41, 0xff, 0xff, 0x33,
	0x00, 0x00, 0x00, 0x8a, 0x6f, 0x04, 0x00, 0x44, 0x00, 0x61, 0x00, 0x74, 0x00, 0x61, 0x00, 0x00,
	0x00, 0x1b, 0x00, 0x00, 0x00, 0x06, 0x4b, 0x95, 0x04, 0x00, 0x4e, 0x00, 0x61, 0x00, 0x6d, 0x00,
	0x65, 0x00, 0x00, 0x00, 0x05, 0x01, 0x04, 0x00, 0x6e, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x65, 0x00,
	0x02, 0x0d, 0x00, 0x00, 0x01, 0x04, 0x41, 0xff, 0xff, 0x35, 0x00, 0x00, 0x00, 0x8a, 0x6f, 0x04,
	0x00, 0x44, 0x00, 0x61, 0x00, 0x74, 0x00, 0x61, 0x00, 0x00, 0x00, 0x1d, 0x00, 0x00, 0x00, 0x06,
	0x4b, 0x95, 0x04, 0x00, 0x4e, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x00, 0x00, 0x05, 0x01,
	0x05, 0x00, 0x76, 0x00, 0x61, 0x00, 0x6c, 0x00, 0x75, 0x00, 0x65, 0x00, 0x02, 0x0d, 0x01, 0x00,
	0x07, 0x04, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xec, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x07, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xfc, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
	0x6e, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
	0x76, 0x00, 0x61, 0x00, 0x6c, 0x00, 0x75, 0x00, 0x65, 0x00, 0x00, 0x00
};

/* Substitution value payloads used by evtx_test_data_build_record:
 *  0: Provider/@Name          (UTF-16 "TestSource")          20 bytes, type 0x01
 *  1: Provider/@Guid          (GUID 16 bytes)                16 bytes, type 0x0f
 *  2: EventID/@Qualifiers     (uint16 16384 or UTF-16 "5")    2 or 4 bytes, type 0x06 or 0x01
 *  3: EventID                 (uint16 1000)                   2 bytes, type 0x06
 *  4: Version                 (uint8 2)                       1 byte,  type 0x04
 *  5: Level                   (uint8 4)                       1 byte,  type 0x04
 *  6: TimeCreated/@SystemTime (FILETIME 8 bytes)              8 bytes, type 0x11
 *  7: Channel                 (UTF-16 "Application")         22 bytes, type 0x01
 *  8: Computer                (UTF-16 "TEST-PC")             14 bytes, type 0x01
 *  9: Security/@UserID        (SID S-1-5-18 or invalid SID)  12 or 2 bytes, type 0x13
 * 10: EventData/Data[0]       (UTF-16 "FirstValue")          20 bytes, type 0x01
 * 11: EventData/Data[1]       (UTF-16 "SecondVal")           18 bytes, type 0x01
 * 12: EventData/BinaryData    (binary 4 bytes)                4 bytes, type 0x0e
 */
const uint8_t evtx_test_data_value_source_name[ 20 ] = {
	'T', 0x00, 'e', 0x00, 's', 0x00, 't', 0x00, 'S', 0x00, 'o', 0x00, 'u', 0x00, 'r', 0x00,
	'c', 0x00, 'e', 0x00
};

const uint8_t evtx_test_data_value_guid[ 16 ] = {
	0x78, 0x56, 0x34, 0x12, 0x34, 0x12, 0x78, 0x56,
	0x9a, 0xbc, 0xde, 0xf0, 0x12, 0x34, 0x56, 0x78
};

const uint8_t evtx_test_data_value_qualifiers_uint16[ 2 ] = {
	0x00, 0x40
};

const uint8_t evtx_test_data_value_qualifiers_utf16[ 4 ] = {
	'5', 0x00, 0x00, 0x00
};

const uint8_t evtx_test_data_value_qualifiers_utf16_short[ 2 ] = {
	'5', 0x00
};

const uint8_t evtx_test_data_value_event_identifier[ 2 ] = {
	0xe8, 0x03
};

const uint8_t evtx_test_data_value_version[ 1 ] = {
	0x02
};

const uint8_t evtx_test_data_value_level[ 1 ] = {
	0x04
};

const uint8_t evtx_test_data_value_filetime[ 8 ] = {
	0x00, 0x80, 0x3e, 0xd5, 0xde, 0xb1, 0x9d, 0x01
};

const uint8_t evtx_test_data_value_channel[ 22 ] = {
	'A', 0x00, 'p', 0x00, 'p', 0x00, 'l', 0x00, 'i', 0x00, 'c', 0x00, 'a', 0x00, 't', 0x00,
	'i', 0x00, 'o', 0x00, 'n', 0x00
};

const uint8_t evtx_test_data_value_computer[ 14 ] = {
	'T', 0x00, 'E', 0x00, 'S', 0x00, 'T', 0x00, '-', 0x00, 'P', 0x00, 'C', 0x00
};

const uint8_t evtx_test_data_value_sid_valid[ 12 ] = {
	0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
	0x12, 0x00, 0x00, 0x00
};

const uint8_t evtx_test_data_value_sid_invalid[ 2 ] = {
	0x01, 0x05
};

const uint8_t evtx_test_data_value_string0[ 20 ] = {
	'F', 0x00, 'i', 0x00, 'r', 0x00, 's', 0x00, 't', 0x00, 'V', 0x00, 'a', 0x00, 'l', 0x00,
	'u', 0x00, 'e', 0x00
};

const uint8_t evtx_test_data_value_string1[ 18 ] = {
	'S', 0x00, 'e', 0x00, 'c', 0x00, 'o', 0x00, 'n', 0x00, 'd', 0x00, 'V', 0x00, 'a', 0x00,
	'l', 0x00
};

const uint8_t evtx_test_data_value_binary[ 4 ] = {
	0xde, 0xad, 0xbe, 0xef
};

/* Computes an IEEE 802.3 CRC-32 checksum over a buffer
 * Returns the CRC-32 checksum
 */
uint32_t evtx_test_data_crc32(
          const uint8_t *buffer,
          size_t size,
          uint32_t initial_value )
{
	size_t byte_index = 0;
	uint32_t crc      = initial_value ^ (uint32_t) 0xffffffffUL;
	int bit_index     = 0;

	for( byte_index = 0;
	     byte_index < size;
	     byte_index++ )
	{
		crc ^= (uint32_t) buffer[ byte_index ];

		for( bit_index = 0;
		     bit_index < 8;
		     bit_index++ )
		{
			if( ( crc & 1 ) != 0 )
			{
				crc = ( crc >> 1 ) ^ (uint32_t) 0xedb88320UL;
			}
			else
			{
				crc >>= 1;
			}
		}
	}
	return( crc ^ (uint32_t) 0xffffffffUL );
}

/* Initializes a BXML builder state
 */
void evtx_test_bxml_initialize(
      evtx_test_bxml_t *bxml,
      uint8_t *buffer,
      size_t capacity,
      size_t start_offset )
{
	bxml->buffer   = buffer;
	bxml->capacity = capacity;
	bxml->offset   = start_offset;
}

/* Appends an 8-bit unsigned integer to the BXML buffer
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_uint8(
     evtx_test_bxml_t *bxml,
     uint8_t value )
{
	if( ( bxml->offset + 1 ) > bxml->capacity )
	{
		return( -1 );
	}
	bxml->buffer[ bxml->offset ] = value;

	bxml->offset += 1;

	return( 1 );
}

/* Appends a 16-bit little-endian unsigned integer to the BXML buffer
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_uint16(
     evtx_test_bxml_t *bxml,
     uint16_t value )
{
	if( ( bxml->offset + 2 ) > bxml->capacity )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( bxml->buffer[ bxml->offset ] ),
	 value );

	bxml->offset += 2;

	return( 1 );
}

/* Appends a 32-bit little-endian unsigned integer to the BXML buffer
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_uint32(
     evtx_test_bxml_t *bxml,
     uint32_t value )
{
	if( ( bxml->offset + 4 ) > bxml->capacity )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( bxml->buffer[ bxml->offset ] ),
	 value );

	bxml->offset += 4;

	return( 1 );
}

/* Appends raw bytes to the BXML buffer
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_bytes(
     evtx_test_bxml_t *bxml,
     const uint8_t *data,
     size_t data_size )
{
	if( ( bxml->offset + data_size ) > bxml->capacity )
	{
		return( -1 );
	}
	if( data_size > 0 )
	{
		if( memory_copy(
		     &( bxml->buffer[ bxml->offset ] ),
		     data,
		     data_size ) == NULL )
		{
			return( -1 );
		}
		bxml->offset += data_size;
	}
	return( 1 );
}

/* Appends a 4-byte name offset pointing to the immediately following inline name
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_inline_name(
     evtx_test_bxml_t *bxml,
     const char *name )
{
	size_t character_index = 0;
	size_t name_length     = 0;

	name_length = narrow_string_length(
	               name );

	/* Name offset points to the byte immediately after this uint32
	 */
	if( evtx_test_bxml_append_uint32(
	     bxml,
	     (uint32_t) ( bxml->offset + 4 ) ) != 1 )
	{
		return( -1 );
	}
	/* Inline name header: next_offset (4), hash (2), number_of_characters (2)
	 */
	if( evtx_test_bxml_append_uint32(
	     bxml,
	     0 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint16(
	     bxml,
	     0 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint16(
	     bxml,
	     (uint16_t) name_length ) != 1 )
	{
		return( -1 );
	}
	for( character_index = 0;
	     character_index < name_length;
	     character_index++ )
	{
		if( evtx_test_bxml_append_uint16(
		     bxml,
		     (uint16_t) (uint8_t) name[ character_index ] ) != 1 )
		{
			return( -1 );
		}
	}
	/* Trailing NUL UTF-16 character
	 */
	if( evtx_test_bxml_append_uint16(
	     bxml,
	     0 ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Starts an OpenStartElementTag (0x01 or 0x41 if has_attributes != 0)
 * Records size_patch_offset so evtx_test_bxml_patch_size can patch element_size
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_start_element(
     evtx_test_bxml_t *bxml,
     const char *name,
     int has_attributes,
     size_t *size_patch_offset )
{
	uint8_t token = 0x01;

	if( has_attributes != 0 )
	{
		token = 0x41;
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     token ) != 1 )
	{
		return( -1 );
	}
	/* Dependency identifier
	 */
	if( evtx_test_bxml_append_uint16(
	     bxml,
	     0xffff ) != 1 )
	{
		return( -1 );
	}
	*size_patch_offset = bxml->offset;

	/* Placeholder for element size
	 */
	if( evtx_test_bxml_append_uint32(
	     bxml,
	     0 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_inline_name(
	     bxml,
	     name ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Patches a previously recorded 32-bit size field
 * Returns 1 if successful
 */
int evtx_test_bxml_patch_size(
     evtx_test_bxml_t *bxml,
     size_t size_patch_offset )
{
	uint32_t size_value = 0;

	size_value = (uint32_t) ( bxml->offset - ( size_patch_offset + 4 ) );

	byte_stream_copy_from_uint32_little_endian(
	 &( bxml->buffer[ size_patch_offset ] ),
	 size_value );

	return( 1 );
}

/* Appends a UTF-16 string value token
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_value_utf16(
     evtx_test_bxml_t *bxml,
     const char *ascii_string )
{
	size_t character_index = 0;
	size_t string_length   = 0;

	string_length = narrow_string_length(
	                 ascii_string );

	/* Value token (0x05), value type = STRING_UTF16 (0x01), number of characters
	 */
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x05 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x01 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint16(
	     bxml,
	     (uint16_t) string_length ) != 1 )
	{
		return( -1 );
	}
	for( character_index = 0;
	     character_index < string_length;
	     character_index++ )
	{
		if( evtx_test_bxml_append_uint16(
		     bxml,
		     (uint16_t) (uint8_t) ascii_string[ character_index ] ) != 1 )
		{
			return( -1 );
		}
	}
	return( 1 );
}

/* Appends an OptionalSubstitution token (0x0e)
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_optional_substitution(
     evtx_test_bxml_t *bxml,
     uint16_t index,
     uint8_t value_type )
{
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x0e ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint16(
	     bxml,
	     index ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     value_type ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Appends an attribute with an OptionalSubstitution value
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_attribute_substitution(
     evtx_test_bxml_t *bxml,
     const char *attribute_name,
     uint16_t substitution_index,
     uint8_t value_type,
     int has_more_attributes )
{
	uint8_t token = 0x06;

	if( has_more_attributes != 0 )
	{
		token = 0x46;
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     token ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_inline_name(
	     bxml,
	     attribute_name ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_optional_substitution(
	     bxml,
	     substitution_index,
	     value_type ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Appends an element containing a single OptionalSubstitution value
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_simple_substitution_element(
     evtx_test_bxml_t *bxml,
     const char *element_name,
     uint16_t substitution_index,
     uint8_t value_type )
{
	size_t element_patch = 0;

	if( evtx_test_bxml_start_element(
	     bxml,
	     element_name,
	     0,
	     &element_patch ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x02 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_optional_substitution(
	     bxml,
	     substitution_index,
	     value_type ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x04 ) != 1 )
	{
		return( -1 );
	}
	evtx_test_bxml_patch_size(
	 bxml,
	 element_patch );

	return( 1 );
}

/* Appends a template value descriptor (uint16 size, uint8 type, uint8 0)
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_value_descriptor(
     evtx_test_bxml_t *bxml,
     uint16_t size,
     uint8_t value_type )
{
	if( evtx_test_bxml_append_uint16(
	     bxml,
	     size ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     value_type ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x00 ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Appends a fragment header (0x0f 0x01 0x01 0x00)
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_fragment_header(
     evtx_test_bxml_t *bxml )
{
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x0f ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x01 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x01 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x00 ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Appends an empty self-closing element <name/>
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_empty_element(
     evtx_test_bxml_t *bxml,
     const char *element_name )
{
	size_t size_patch_offset = 0;

	if( evtx_test_bxml_start_element(
	     bxml,
	     element_name,
	     0,
	     &size_patch_offset ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x03 ) != 1 )
	{
		return( -1 );
	}
	evtx_test_bxml_patch_size(
	 bxml,
	 size_patch_offset );

	return( 1 );
}

/* Appends a <Data Name="attr_value">[subst]</Data> element
 * Returns 1 if successful or -1 on error
 */
int evtx_test_bxml_append_named_data_element(
     evtx_test_bxml_t *bxml,
     const char *attribute_value,
     uint16_t substitution_index,
     uint8_t value_type )
{
	size_t attribute_patch = 0;
	size_t element_patch   = 0;

	if( evtx_test_bxml_start_element(
	     bxml,
	     "Data",
	     1,
	     &element_patch ) != 1 )
	{
		return( -1 );
	}
	attribute_patch = bxml->offset;

	if( evtx_test_bxml_append_uint32(
	     bxml,
	     0 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x06 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_inline_name(
	     bxml,
	     "Name" ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_value_utf16(
	     bxml,
	     attribute_value ) != 1 )
	{
		return( -1 );
	}
	evtx_test_bxml_patch_size(
	 bxml,
	 attribute_patch );

	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x02 ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_optional_substitution(
	     bxml,
	     substitution_index,
	     value_type ) != 1 )
	{
		return( -1 );
	}
	if( evtx_test_bxml_append_uint8(
	     bxml,
	     0x04 ) != 1 )
	{
		return( -1 );
	}
	evtx_test_bxml_patch_size(
	 bxml,
	 element_patch );

	return( 1 );
}

/* Builds a complete EVTX event record inside chunk_buffer at record_offset
 * Sets *record_size to the total record size (including 24-byte header and trailing 4-byte size copy)
 * Returns 1 if successful or -1 on error
 */
int evtx_test_data_build_record(
     uint8_t *chunk_buffer,
     size_t chunk_buffer_size,
     size_t record_offset,
     uint64_t record_identifier,
     uint64_t written_time,
     int mode,
     size_t *record_size,
     libcerror_error_t **error )
{
	evtx_test_bxml_t bxml;

	static char *function         = "evtx_test_data_build_record";
	size_t attribute_patch        = 0;
	size_t element_patch          = 0;
	size_t event_patch            = 0;
	size_t inner_data_start       = 0;
	size_t inner_template_patch   = 0;
	size_t inner_value_size_patch = 0;
	size_t sub_element_patch      = 0;
	size_t system_patch           = 0;
	size_t template_size_patch    = 0;
	size_t total_size             = 0;
	uint8_t qualifiers_type       = 0x06;
	int element_index             = 0;

	if( chunk_buffer == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid chunk buffer.",
		 function );

		return( -1 );
	}
	if( ( record_offset + 28 ) >= chunk_buffer_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid record offset value out of bounds.",
		 function );

		return( -1 );
	}
	/* Event record header (24 bytes)
	 */
	chunk_buffer[ record_offset + 0 ] = 0x2a;
	chunk_buffer[ record_offset + 1 ] = 0x2a;
	chunk_buffer[ record_offset + 2 ] = 0x00;
	chunk_buffer[ record_offset + 3 ] = 0x00;

	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_buffer[ record_offset + 8 ] ),
	 record_identifier );

	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_buffer[ record_offset + 16 ] ),
	 written_time );

	evtx_test_bxml_initialize(
	 &bxml,
	 chunk_buffer,
	 chunk_buffer_size,
	 record_offset + 24 );

	/* Outer FragmentHeader
	 */
	if( evtx_test_bxml_append_fragment_header(
	     &bxml ) != 1 )
	{
		goto on_error;
	}
	if( ( mode == EVTX_TEST_RECORD_MODE_MINIMAL )
	 || ( mode == EVTX_TEST_RECORD_MODE_MISSING_ATTRIBUTES ) )
	{
		/* Minimal inline <Event><System>...</System></Event>
		 */
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "Event",
		     0,
		     &event_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "System",
		     0,
		     &system_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		if( mode == EVTX_TEST_RECORD_MODE_MISSING_ATTRIBUTES )
		{
			if( evtx_test_bxml_append_empty_element(
			     &bxml,
			     "Provider" ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_empty_element(
			     &bxml,
			     "TimeCreated" ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_empty_element(
			     &bxml,
			     "Security" ) != 1 )
			{
				goto on_error;
			}
		}
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "EventID",
		     0,
		     &element_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_utf16(
		     &bxml,
		     "1000" ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 element_patch );

		if( evtx_test_bxml_start_element(
		     &bxml,
		     "Level",
		     0,
		     &element_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_utf16(
		     &bxml,
		     "4" ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 element_patch );

		/* Close System element
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 system_patch );

		if( mode == EVTX_TEST_RECORD_MODE_MISSING_ATTRIBUTES )
		{
			if( evtx_test_bxml_append_empty_element(
			     &bxml,
			     "EventData" ) != 1 )
			{
				goto on_error;
			}
		}
		/* Close Event element
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 event_patch );

		/* EOF token
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x00 ) != 1 )
		{
			goto on_error;
		}
	}
	else if( mode == EVTX_TEST_RECORD_MODE_EXCESSIVE_STRINGS )
	{
		/* Outer TemplateInstance with 65 <Item> elements referencing a single
		 * nested BINARY_XML template containing 64 <Data> leaves (65 * 64 = 4160 > 4096)
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x0c ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0x11223344 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     (uint32_t) ( bxml.offset + 4 ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_guid,
		     16 ) != 1 )
		{
			goto on_error;
		}
		template_size_patch = bxml.offset;

		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_fragment_header(
		     &bxml ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "Event",
		     0,
		     &event_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "EventData",
		     0,
		     &element_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		for( element_index = 0;
		     element_index < 65;
		     element_index++ )
		{
			if( evtx_test_bxml_append_simple_substitution_element(
			     &bxml,
			     "I",
			     0,
			     0x21 ) != 1 )
			{
				goto on_error;
			}
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 element_patch );

		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 event_patch );

		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x00 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 template_size_patch );

		/* Outer TemplateInstanceValues: 1 BINARY_XML value
		 */
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     1 ) != 1 )
		{
			goto on_error;
		}
		inner_value_size_patch = bxml.offset;

		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     0,
		     0x21 ) != 1 )
		{
			goto on_error;
		}
		inner_data_start = bxml.offset;

		/* Inner FragmentHeader + TemplateInstance with 64 <D> leaves
		 */
		if( evtx_test_bxml_append_fragment_header(
		     &bxml ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x0c ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0x22334455 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     (uint32_t) ( bxml.offset + 4 ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_guid,
		     16 ) != 1 )
		{
			goto on_error;
		}
		inner_template_patch = bxml.offset;

		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_fragment_header(
		     &bxml ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "G",
		     0,
		     &sub_element_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		for( element_index = 0;
		     element_index < 64;
		     element_index++ )
		{
			if( evtx_test_bxml_append_simple_substitution_element(
			     &bxml,
			     "D",
			     0,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 sub_element_patch );

		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x00 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 inner_template_patch );

		/* Inner TemplateInstanceValues: 1 UTF-16LE string ("5")
		 */
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     1 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_qualifiers_utf16_short ),
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_qualifiers_utf16_short,
		     sizeof( evtx_test_data_value_qualifiers_utf16_short ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x00 ) != 1 )
		{
			goto on_error;
		}
		byte_stream_copy_from_uint16_little_endian(
		 &( bxml.buffer[ inner_value_size_patch ] ),
		 (uint16_t) ( bxml.offset - inner_data_start ) );

		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x00 ) != 1 )
		{
			goto on_error;
		}
	}
	else
	{
		/* TemplateInstance (0x0c)
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x0c ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0x11223344 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     (uint32_t) ( bxml.offset + 4 ) ) != 1 )
		{
			goto on_error;
		}
		/* Inline TemplateDefinition header (24 bytes): next_offset (4), guid (16), size (4)
		 */
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_guid,
		     16 ) != 1 )
		{
			goto on_error;
		}
		template_size_patch = bxml.offset;

		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		/* Inner FragmentHeader
		 */
		if( evtx_test_bxml_append_fragment_header(
		     &bxml ) != 1 )
		{
			goto on_error;
		}
		/* Event element
		 */
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "Event",
		     0,
		     &event_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		/* System element
		 */
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "System",
		     0,
		     &system_patch ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		/* Provider element: Name=subst(0) Guid=subst(1)
		 */
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "Provider",
		     1,
		     &element_patch ) != 1 )
		{
			goto on_error;
		}
		attribute_patch = bxml.offset;

		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_attribute_substitution(
		     &bxml,
		     "Name",
		     0,
		     0x01,
		     1 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_attribute_substitution(
		     &bxml,
		     "Guid",
		     1,
		     ( mode == EVTX_TEST_RECORD_MODE_EMPTY_ATTR_AND_BINARY ) ? 0x0e : 0x0f,
		     0 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 attribute_patch );

		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x03 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 element_patch );

		/* EventID element: Qualifiers=subst(2), value=subst(3)
		 */
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "EventID",
		     1,
		     &element_patch ) != 1 )
		{
			goto on_error;
		}
		attribute_patch = bxml.offset;

		if( ( mode == EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS )
		 || ( mode == EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS_UNTERMINATED ) )
		{
			qualifiers_type = 0x01;
		}
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_attribute_substitution(
		     &bxml,
		     "Qualifiers",
		     2,
		     qualifiers_type,
		     0 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 attribute_patch );

		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x02 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_optional_substitution(
		     &bxml,
		     3,
		     0x06 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 element_patch );

		/* Version and Level elements
		 */
		if( evtx_test_bxml_append_simple_substitution_element(
		     &bxml,
		     "Version",
		     4,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_simple_substitution_element(
		     &bxml,
		     "Level",
		     5,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		/* TimeCreated element: SystemTime=subst(6)
		 */
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "TimeCreated",
		     1,
		     &element_patch ) != 1 )
		{
			goto on_error;
		}
		attribute_patch = bxml.offset;

		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_attribute_substitution(
		     &bxml,
		     "SystemTime",
		     6,
		     0x11,
		     0 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 attribute_patch );

		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x03 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 element_patch );

		/* Channel and Computer elements
		 */
		if( evtx_test_bxml_append_simple_substitution_element(
		     &bxml,
		     "Channel",
		     7,
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_simple_substitution_element(
		     &bxml,
		     "Computer",
		     8,
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		/* Security element: UserID=subst(9)
		 */
		if( evtx_test_bxml_start_element(
		     &bxml,
		     "Security",
		     1,
		     &element_patch ) != 1 )
		{
			goto on_error;
		}
		attribute_patch = bxml.offset;

		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     0 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_attribute_substitution(
		     &bxml,
		     "UserID",
		     9,
		     0x13,
		     0 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 attribute_patch );

		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x03 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 element_patch );

		/* Close System element
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 system_patch );

		if( mode == EVTX_TEST_RECORD_MODE_USER_DATA )
		{
			/* UserData element
			 */
			if( evtx_test_bxml_start_element(
			     &bxml,
			     "UserData",
			     0,
			     &element_patch ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x02 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_start_element(
			     &bxml,
			     "EventXML",
			     0,
			     &sub_element_patch ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x02 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_simple_substitution_element(
			     &bxml,
			     "Param1",
			     10,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_simple_substitution_element(
			     &bxml,
			     "Param2",
			     11,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x04 ) != 1 )
			{
				goto on_error;
			}
			evtx_test_bxml_patch_size(
			 &bxml,
			 sub_element_patch );

			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x04 ) != 1 )
			{
				goto on_error;
			}
			evtx_test_bxml_patch_size(
			 &bxml,
			 element_patch );
		}
		else if( mode == EVTX_TEST_RECORD_MODE_PROCESSING_ERROR )
		{
			/* ProcessingErrorData element
			 */
			if( evtx_test_bxml_start_element(
			     &bxml,
			     "ProcessingErrorData",
			     0,
			     &element_patch ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x02 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_simple_substitution_element(
			     &bxml,
			     "ErrorCode",
			     10,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x04 ) != 1 )
			{
				goto on_error;
			}
			evtx_test_bxml_patch_size(
			 &bxml,
			 element_patch );
		}
		else if( mode == EVTX_TEST_RECORD_MODE_TEMPLATE_MATCH )
		{
			/* EventData element matching evtx_test_template_definition_data1
			 */
			if( evtx_test_bxml_start_element(
			     &bxml,
			     "EventData",
			     0,
			     &element_patch ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x02 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_named_data_element(
			     &bxml,
			     "name",
			     10,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_named_data_element(
			     &bxml,
			     "value",
			     11,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x04 ) != 1 )
			{
				goto on_error;
			}
			evtx_test_bxml_patch_size(
			 &bxml,
			 element_patch );
		}
		else
		{
			/* EventData element
			 */
			if( evtx_test_bxml_start_element(
			     &bxml,
			     "EventData",
			     0,
			     &element_patch ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x02 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_simple_substitution_element(
			     &bxml,
			     "Data",
			     10,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_simple_substitution_element(
			     &bxml,
			     "Data",
			     11,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_simple_substitution_element(
			     &bxml,
			     "BinaryData",
			     12,
			     0x0e ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_uint8(
			     &bxml,
			     0x04 ) != 1 )
			{
				goto on_error;
			}
			evtx_test_bxml_patch_size(
			 &bxml,
			 element_patch );
		}
		/* Close Event element
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		evtx_test_bxml_patch_size(
		 &bxml,
		 event_patch );

		/* Inner EOF token
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x00 ) != 1 )
		{
			goto on_error;
		}
		/* Patch template_definition_data_size
		 */
		evtx_test_bxml_patch_size(
		 &bxml,
		 template_size_patch );

		/* TemplateInstanceValues: 13 values
		 */
		if( evtx_test_bxml_append_uint32(
		     &bxml,
		     13 ) != 1 )
		{
			goto on_error;
		}
		/* Value descriptors: uint16 size, uint8 type, uint8 0
		 */
		if( mode == EVTX_TEST_RECORD_MODE_EMPTY_ATTR_AND_BINARY )
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     0,
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_binary ),
			     0x0e ) != 1 )
			{
				goto on_error;
			}
		}
		else
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_source_name ),
			     0x01 ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_guid ),
			     0x0f ) != 1 )
			{
				goto on_error;
			}
		}
		if( mode == EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS )
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_qualifiers_utf16 ),
			     0x01 ) != 1 )
			{
				goto on_error;
			}
		}
		else if( mode == EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS_UNTERMINATED )
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_qualifiers_utf16_short ),
			     0x01 ) != 1 )
			{
				goto on_error;
			}
		}
		else
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_qualifiers_uint16 ),
			     0x06 ) != 1 )
			{
				goto on_error;
			}
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_event_identifier ),
		     0x06 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_version ),
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_level ),
		     0x04 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_filetime ),
		     0x11 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_channel ),
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_computer ),
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( mode == EVTX_TEST_RECORD_MODE_INVALID_SECURITY_IDENTIFIER )
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_sid_invalid ),
			     0x13 ) != 1 )
			{
				goto on_error;
			}
		}
		else
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_sid_valid ),
			     0x13 ) != 1 )
			{
				goto on_error;
			}
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_string0 ),
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_value_descriptor(
		     &bxml,
		     sizeof( evtx_test_data_value_string1 ),
		     0x01 ) != 1 )
		{
			goto on_error;
		}
		if( mode == EVTX_TEST_RECORD_MODE_EMPTY_ATTR_AND_BINARY )
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     0,
			     0x0e ) != 1 )
			{
				goto on_error;
			}
		}
		else
		{
			if( evtx_test_bxml_append_value_descriptor(
			     &bxml,
			     sizeof( evtx_test_data_value_binary ),
			     0x0e ) != 1 )
			{
				goto on_error;
			}
		}
		/* Value payloads
		 */
		if( mode == EVTX_TEST_RECORD_MODE_EMPTY_ATTR_AND_BINARY )
		{
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_binary,
			     sizeof( evtx_test_data_value_binary ) ) != 1 )
			{
				goto on_error;
			}
		}
		else
		{
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_source_name,
			     sizeof( evtx_test_data_value_source_name ) ) != 1 )
			{
				goto on_error;
			}
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_guid,
			     sizeof( evtx_test_data_value_guid ) ) != 1 )
			{
				goto on_error;
			}
		}
		if( mode == EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS )
		{
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_qualifiers_utf16,
			     sizeof( evtx_test_data_value_qualifiers_utf16 ) ) != 1 )
			{
				goto on_error;
			}
		}
		else if( mode == EVTX_TEST_RECORD_MODE_UTF16_QUALIFIERS_UNTERMINATED )
		{
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_qualifiers_utf16_short,
			     sizeof( evtx_test_data_value_qualifiers_utf16_short ) ) != 1 )
			{
				goto on_error;
			}
		}
		else
		{
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_qualifiers_uint16,
			     sizeof( evtx_test_data_value_qualifiers_uint16 ) ) != 1 )
			{
				goto on_error;
			}
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_event_identifier,
		     sizeof( evtx_test_data_value_event_identifier ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_version,
		     sizeof( evtx_test_data_value_version ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_level,
		     sizeof( evtx_test_data_value_level ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_filetime,
		     sizeof( evtx_test_data_value_filetime ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_channel,
		     sizeof( evtx_test_data_value_channel ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_computer,
		     sizeof( evtx_test_data_value_computer ) ) != 1 )
		{
			goto on_error;
		}
		if( mode == EVTX_TEST_RECORD_MODE_INVALID_SECURITY_IDENTIFIER )
		{
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_sid_invalid,
			     sizeof( evtx_test_data_value_sid_invalid ) ) != 1 )
			{
				goto on_error;
			}
		}
		else
		{
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_sid_valid,
			     sizeof( evtx_test_data_value_sid_valid ) ) != 1 )
			{
				goto on_error;
			}
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_string0,
		     sizeof( evtx_test_data_value_string0 ) ) != 1 )
		{
			goto on_error;
		}
		if( evtx_test_bxml_append_bytes(
		     &bxml,
		     evtx_test_data_value_string1,
		     sizeof( evtx_test_data_value_string1 ) ) != 1 )
		{
			goto on_error;
		}
		if( mode != EVTX_TEST_RECORD_MODE_EMPTY_ATTR_AND_BINARY )
		{
			if( evtx_test_bxml_append_bytes(
			     &bxml,
			     evtx_test_data_value_binary,
			     sizeof( evtx_test_data_value_binary ) ) != 1 )
			{
				goto on_error;
			}
		}
		/* Outer EOF token
		 */
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x00 ) != 1 )
		{
			goto on_error;
		}
	}
	/* Align record size to 4 bytes before trailing size copy
	 */
	while( ( ( bxml.offset - record_offset ) % 4 ) != 0 )
	{
		if( evtx_test_bxml_append_uint8(
		     &bxml,
		     0x00 ) != 1 )
		{
			goto on_error;
		}
	}
	total_size = ( bxml.offset - record_offset ) + 4;

	if( evtx_test_bxml_append_uint32(
	     &bxml,
	     (uint32_t) total_size ) != 1 )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_buffer[ record_offset + 4 ] ),
	 (uint32_t) total_size );

	if( record_size != NULL )
	{
		*record_size = total_size;
	}
	return( 1 );

on_error:
	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
	 "%s: unable to build record data.",
	 function );

	return( -1 );
}

/* Builds a 4096-byte EVTX file header
 * Returns 1 if successful or -1 on error
 */
int evtx_test_data_build_file_header(
     uint8_t *header_buffer,
     uint64_t first_chunk_number,
     uint64_t last_chunk_number,
     uint32_t number_of_chunks,
     uint32_t file_flags,
     libcerror_error_t **error )
{
	static char *function = "evtx_test_data_build_file_header";
	uint32_t checksum     = 0;

	if( header_buffer == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid header buffer.",
		 function );

		return( -1 );
	}
	if( memory_set(
	     header_buffer,
	     0,
	     4096 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear header buffer.",
		 function );

		return( -1 );
	}
	if( memory_copy(
	     header_buffer,
	     "ElfFile\x00",
	     8 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy file signature.",
		 function );

		return( -1 );
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( header_buffer[ 8 ] ),
	 first_chunk_number );

	byte_stream_copy_from_uint64_little_endian(
	 &( header_buffer[ 16 ] ),
	 last_chunk_number );

	/* Next record identifier
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( header_buffer[ 24 ] ),
	 (uint64_t) 10 );

	/* Header size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( header_buffer[ 32 ] ),
	 (uint32_t) 128 );

	/* Minor format version
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( header_buffer[ 36 ] ),
	 (uint16_t) 1 );

	/* Major format version
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( header_buffer[ 38 ] ),
	 (uint16_t) 3 );

	/* Header block size
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( header_buffer[ 40 ] ),
	 (uint16_t) 4096 );

	byte_stream_copy_from_uint32_little_endian(
	 &( header_buffer[ 42 ] ),
	 number_of_chunks );

	byte_stream_copy_from_uint32_little_endian(
	 &( header_buffer[ 120 ] ),
	 file_flags );

	checksum = evtx_test_data_crc32(
	            header_buffer,
	            120,
	            0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( header_buffer[ 124 ] ),
	 checksum );

	return( 1 );
}

/* Builds a 65536-byte EVTX chunk with 2 active records (FULL and MINIMAL)
 * and optionally 1 recovered record in free space
 * Returns 1 if successful or -1 on error
 */
int evtx_test_data_build_chunk(
     uint8_t *chunk_buffer,
     int include_recovered_record,
     size_t *first_record_offset,
     size_t *recovered_record_offset,
     libcerror_error_t **error )
{
	static char *function    = "evtx_test_data_build_chunk";
	size_t free_space_offset = 0;
	size_t record1_offset    = 512;
	size_t record1_size      = 0;
	size_t record2_offset    = 0;
	size_t record2_size      = 0;
	size_t recovered_offset  = 0;
	size_t recovered_size    = 0;
	uint32_t header_crc      = 0;
	uint32_t records_crc     = 0;

	if( chunk_buffer == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid chunk buffer.",
		 function );

		return( -1 );
	}
	if( memory_set(
	     chunk_buffer,
	     0,
	     65536 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear chunk buffer.",
		 function );

		return( -1 );
	}
	if( memory_copy(
	     chunk_buffer,
	     "ElfChnk\x00",
	     8 ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy chunk signature.",
		 function );

		return( -1 );
	}
	if( evtx_test_data_build_record(
	     chunk_buffer,
	     65536,
	     record1_offset,
	     1,
	     (uint64_t) 0x019db1ded53e8000ULL,
	     EVTX_TEST_RECORD_MODE_FULL,
	     &record1_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
		 "%s: unable to build first record.",
		 function );

		return( -1 );
	}
	record2_offset = record1_offset + record1_size;

	if( evtx_test_data_build_record(
	     chunk_buffer,
	     65536,
	     record2_offset,
	     2,
	     (uint64_t) 0x019db1ded53e8001ULL,
	     EVTX_TEST_RECORD_MODE_MINIMAL,
	     &record2_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
		 "%s: unable to build second record.",
		 function );

		return( -1 );
	}
	free_space_offset = record2_offset + record2_size;

	if( include_recovered_record != 0 )
	{
		recovered_offset = free_space_offset + 16;

		if( evtx_test_data_build_record(
		     chunk_buffer,
		     65536,
		     recovered_offset,
		     3,
		     (uint64_t) 0x019db1ded53e8002ULL,
		     EVTX_TEST_RECORD_MODE_USER_DATA,
		     &recovered_size,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
			 "%s: unable to build recovered record.",
			 function );

			return( -1 );
		}
	}
	/* First event record number
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_buffer[ 8 ] ),
	 (uint64_t) 1 );

	/* Last event record number
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_buffer[ 16 ] ),
	 (uint64_t) 2 );

	/* First event record identifier
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_buffer[ 24 ] ),
	 (uint64_t) 1 );

	/* Last event record identifier
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( chunk_buffer[ 32 ] ),
	 (uint64_t) 2 );

	/* Header size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_buffer[ 40 ] ),
	 (uint32_t) 128 );

	/* Last event record offset
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_buffer[ 44 ] ),
	 (uint32_t) record2_offset );

	/* Free space offset
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_buffer[ 48 ] ),
	 (uint32_t) free_space_offset );

	records_crc = evtx_test_data_crc32(
	               &( chunk_buffer[ 512 ] ),
	               free_space_offset - 512,
	               0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_buffer[ 52 ] ),
	 records_crc );

	header_crc = evtx_test_data_crc32(
	              chunk_buffer,
	              120,
	              0 );

	header_crc = evtx_test_data_crc32(
	              &( chunk_buffer[ 128 ] ),
	              384,
	              header_crc );

	byte_stream_copy_from_uint32_little_endian(
	 &( chunk_buffer[ 124 ] ),
	 header_crc );

	if( first_record_offset != NULL )
	{
		*first_record_offset = record1_offset;
	}
	if( recovered_record_offset != NULL )
	{
		*recovered_record_offset = recovered_offset;
	}
	return( 1 );
}

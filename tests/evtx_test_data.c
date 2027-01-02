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
/*
 * Generates a synthetic registry file (hive) image
 *
 * The image consists of a base block, a single hive bin and cells that
 * contain a root key, sub keys and values, similar to a Windows SYSTEM hive.
 * Returns a pointer to the generated image or NULL on error
 */

#define EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS	19
#define EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES	11

/* Key names, in placement order
 */
static const char *const evtx_test_data_registry_key_names[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS ] = {
	"$$$PROTO.HIV",                          /* 0 root key */
	"Microsoft",                                /* 1 */
	"Windows NT",                                 /* 2 */
	"CurrentVersion",                              /* 3 SOFTWARE CurrentVersion */
	"Windows",                                   /* 4 */
	"CurrentVersion",                              /* 5 WINEVT CurrentVersion */
	"WINEVT",                                      /* 6 */
	"Publishers",                                 /* 7 */
	"{11111111-1111-1111-1111-111111111111}",     /* 8 provider identifier */
	"ControlSet001",                                /* 9 */
	"Services",                                   /* 10 */
	"Eventlog",                                    /* 11 */
	"System",                                       /* 12 */
	"TestEventSource1",                             /* 13 */
	"ControlSet002",                                /* 14 */
	"Services",                                   /* 15 */
	"Eventlog",                                    /* 16 */
	"System",                                       /* 17 */
	"TestEventSource2"                              /* 18 */
};

/* Parent key index per key, -1 for the root key
 */
static const int evtx_test_data_registry_key_parent[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS ] = {
	-1, 0, 1, 2, 1, 4, 5, 6, 7, 0, 9, 10, 11, 12, 0, 14, 15, 16, 17
};

/* Number of sub keys per key, in placement order
 */
static const int evtx_test_data_registry_key_sub_key_counts[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS ] = {
	3, 2, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0
};

/* Sub key indices per key, flattened in placement order
 */
static const int evtx_test_data_registry_key_sub_keys[ 18 ] = {
	1, 9, 14, 2, 4, 3, 5, 6, 7, 8, 10, 11, 12, 13, 15, 16, 17, 18
};

/* Number of values per key, in placement order
 */
static const int evtx_test_data_registry_key_value_counts[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS ] = {
	0, 0, 0, 1, 0, 0, 0, 0, 4, 1, 0, 0, 0, 4, 0, 0, 0, 0, 1
};

/* Value indices per key, flattened in placement order
 */
static const int evtx_test_data_registry_key_values[ 11 ] = {
	0, 1, 6, 7, 8, 5, 2, 3, 9, 10, 4
};

/* Value names, in placement order
 */
static const char *const evtx_test_data_registry_value_names[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES ] = {
	"SystemRoot",
	"TestValue",
	"TestValue1",
	"TestValue2",
	"TestValue1",
	"Current",
	"ResourceFileName",
	"MessageFileName",
	"ParameterFileName",
	"EventMessageFile",
	"ParameterMessageFile"
};

/* Value types, in placement order
 */
static const uint32_t evtx_test_data_registry_value_types[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES ] = {
	0x00000001, 0x00000001, 0x00000001, 0x00000004, 0x00000001, 0x00000004,
	0x00000001, 0x00000001, 0x00000001, 0x00000001, 0x00000001
};

/* Value string data, in placement order; NULL for values with inline data
 */
static const char *const evtx_test_data_registry_value_strings[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES ] = {
	"C:\\Windows",
	"TestProviderValue",
	"TestStringValue1",
	NULL,
	"TestStringValue2",
	NULL,
	"evtx_test_resource_file.dll",
	"evtx_test_message_file.dll",
	"evtx_test_parameter_file.dll",
	"evtx_test_event_message_file.dll",
	"evtx_test_parameter_message_file.dll"
};

/* Value inline data sizes, in placement order; 0 for values with external data
 */
static const size_t evtx_test_data_registry_value_inline_sizes[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES ] = {
	0, 0, 0, 4, 0, 4, 0, 0, 0, 0, 0
};

/* Value inline data, in placement order
 */
static const uint32_t evtx_test_data_registry_value_inline_data[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES ] = {
	0x00000000, 0x00000000, 0x00000000, 0x12345678, 0x00000000, 0x00000001,
	0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

/* Returns the total size of a hive bin cell that contains payload_size bytes
 * A cell consists of a 4-byte size prefix and the payload data and the
 * total cell size is a multiple of 8
 */
static size_t evtx_test_data_registry_cell_size(
               size_t payload_size )
{
	size_t cell_size = 0;

	cell_size = payload_size + 4;
	cell_size = ( ( cell_size + 7 ) / 8 ) * 8;

	return( cell_size );
}

uint8_t *evtx_test_data_generate_registry_file(
          size_t *file_size,
          libcerror_error_t **error )
{
	static char *function = "evtx_test_data_generate_registry_file";
	uint8_t *file_data    = NULL;
	size_t file_data_size = 0;
	size_t bin_area_size  = 0;
	size_t cursor         = 0;
	size_t key_area_offset[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS ];
	size_t sub_key_list_area_offset[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS ];
	size_t values_list_area_offset[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS ];
	size_t value_key_area_offset[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES ];
	size_t value_data_area_offset[ EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES ];
	size_t sub_key_list_position = 0;
	size_t value_position        = 0;
	size_t calculated_xor32_checksum = 0;
	size_t checksum_offset       = 0;
	size_t key_index             = 0;
	size_t value_index           = 0;
	size_t name_length           = 0;
	size_t string_length         = 0;
	size_t string_index          = 0;
	size_t sub_key_index         = 0;
	size_t number_of_sub_keys    = 0;
	size_t number_of_values      = 0;
	size_t parent_key_index      = 0;
	size_t sub_key_count         = 0;
	size_t value_count           = 0;
	size_t inline_size           = 0;
	uint32_t value_32bit         = 0;
	uint8_t *named_key_data      = NULL;
	uint8_t *sub_key_list_data   = NULL;
	uint8_t *values_list_data    = NULL;
	uint8_t *value_key_data      = NULL;
	uint8_t *value_data          = NULL;

	if( file_size == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file size.",
		 function );

		return( NULL );
	}
	/* Compute the cell offsets
	 */
	cursor = 32;

	for( key_index = 0;
	     key_index < (size_t) EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS;
	     key_index++ )
	{
		key_area_offset[ key_index ] = cursor;

		name_length = narrow_string_length(
		               evtx_test_data_registry_key_names[ key_index ] );

		cursor += evtx_test_data_registry_cell_size(
		           76 + name_length );
	}
	for( key_index = 0;
	     key_index < (size_t) EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS;
	     key_index++ )
	{
		sub_key_list_area_offset[ key_index ] = 0;

		if( evtx_test_data_registry_key_sub_key_counts[ key_index ] > 0 )
		{
			sub_key_list_area_offset[ key_index ] = cursor;

			cursor += evtx_test_data_registry_cell_size(
			           4 + ( 8 * (size_t) evtx_test_data_registry_key_sub_key_counts[ key_index ] ) );
		}
	}
	for( key_index = 0;
	     key_index < (size_t) EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS;
	     key_index++ )
	{
		values_list_area_offset[ key_index ] = 0;

		if( evtx_test_data_registry_key_value_counts[ key_index ] > 0 )
		{
			values_list_area_offset[ key_index ] = cursor;

			cursor += evtx_test_data_registry_cell_size(
			           4 * (size_t) evtx_test_data_registry_key_value_counts[ key_index ] );
		}
	}
	for( value_index = 0;
	     value_index < (size_t) EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES;
	     value_index++ )
	{
		value_key_area_offset[ value_index ] = cursor;

		name_length = narrow_string_length(
		               evtx_test_data_registry_value_names[ value_index ] );

		cursor += evtx_test_data_registry_cell_size(
		           20 + name_length );

		value_data_area_offset[ value_index ] = 0;

		if( evtx_test_data_registry_value_strings[ value_index ] != NULL )
		{
			value_data_area_offset[ value_index ] = cursor;

			string_length = narrow_string_length(
			                 evtx_test_data_registry_value_strings[ value_index ] );

			cursor += evtx_test_data_registry_cell_size(
			           2 * string_length );
		}
	}
	bin_area_size = cursor;

	file_data_size = 4096 + bin_area_size;

	file_data = memory_allocate(
	             file_data_size );

	if( file_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create registry file data.",
		 function );

		return( NULL );
	}
	if( memory_set(
	     file_data,
	     0,
	     file_data_size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear registry file data.",
		 function );

		memory_free(
		 file_data );

		return( NULL );
	}
	/* Base block
	 */
	memory_copy(
	 file_data,
	 "regf",
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x14 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x18 ] ),
	 (uint32_t) 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x20 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x24 ] ),
	 (uint32_t) key_area_offset[ 0 ] );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x28 ] ),
	 (uint32_t) bin_area_size );

	for( checksum_offset = 0;
	     checksum_offset < 508;
	     checksum_offset += 4 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( file_data[ checksum_offset ] ),
		 value_32bit );

		calculated_xor32_checksum ^= value_32bit;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 508 ] ),
	 (uint32_t) calculated_xor32_checksum );

	/* Hive bin header
	 */
	memory_copy(
	 &( file_data[ 4096 ] ),
	 "hbin",
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4100 ] ),
	 (uint32_t) 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4104 ] ),
	 (uint32_t) bin_area_size );

	/* Named key cells
	 */
	sub_key_list_position = 0;

	for( key_index = 0;
	     key_index < (size_t) EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS;
	     key_index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( file_data[ 4096 + key_area_offset[ key_index ] ] ),
		 (uint32_t) ( 0 - (int32_t) evtx_test_data_registry_cell_size(
		                             76 + narrow_string_length(
		                                   evtx_test_data_registry_key_names[ key_index ] ) ) ) );

		named_key_data = &( file_data[ 4096 + key_area_offset[ key_index ] + 4 ] );

		memory_copy(
		 named_key_data,
		 "nk",
		 2 );

		byte_stream_copy_from_uint16_little_endian(
		 &( named_key_data[ 2 ] ),
		 (uint16_t) 0x0020 );

		if( evtx_test_data_registry_key_parent[ key_index ] != -1 )
		{
			parent_key_index = (size_t) evtx_test_data_registry_key_parent[ key_index ];

			byte_stream_copy_from_uint32_little_endian(
			 &( named_key_data[ 0x10 ] ),
			 (uint32_t) key_area_offset[ parent_key_index ] );
		}
		else
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( named_key_data[ 0x10 ] ),
			 (uint32_t) 0 );
		}
		number_of_sub_keys = (size_t) evtx_test_data_registry_key_sub_key_counts[ key_index ];

		byte_stream_copy_from_uint32_little_endian(
		 &( named_key_data[ 0x14 ] ),
		 (uint32_t) number_of_sub_keys );

		byte_stream_copy_from_uint32_little_endian(
		 &( named_key_data[ 0x1C ] ),
		 ( number_of_sub_keys > 0 )
		 ? (uint32_t) sub_key_list_area_offset[ key_index ]
		 : (uint32_t) 0xffffffff );

		number_of_values = (size_t) evtx_test_data_registry_key_value_counts[ key_index ];

		byte_stream_copy_from_uint32_little_endian(
		 &( named_key_data[ 0x24 ] ),
		 (uint32_t) number_of_values );

		byte_stream_copy_from_uint32_little_endian(
		 &( named_key_data[ 0x28 ] ),
		 ( number_of_values > 0 )
		 ? (uint32_t) values_list_area_offset[ key_index ]
		 : (uint32_t) 0xffffffff );

		byte_stream_copy_from_uint32_little_endian(
		 &( named_key_data[ 0x2C ] ),
		 (uint32_t) 0xffffffff );

		byte_stream_copy_from_uint32_little_endian(
		 &( named_key_data[ 0x30 ] ),
		 (uint32_t) 0xffffffff );

		name_length = narrow_string_length(
		               evtx_test_data_registry_key_names[ key_index ] );

		byte_stream_copy_from_uint16_little_endian(
		 &( named_key_data[ 0x48 ] ),
		 (uint16_t) name_length );

		memory_copy(
		 &( named_key_data[ 0x4C ] ),
		 evtx_test_data_registry_key_names[ key_index ],
		 name_length );

		sub_key_list_position += number_of_sub_keys;
	}
	/* Sub key list cells
	 */
	sub_key_list_position = 0;

	for( key_index = 0;
	     key_index < (size_t) EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS;
	     key_index++ )
	{
		sub_key_count = (size_t) evtx_test_data_registry_key_sub_key_counts[ key_index ];

		if( sub_key_count > 0 )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( file_data[ 4096 + sub_key_list_area_offset[ key_index ] ] ),
			 (uint32_t) ( 0 - (int32_t) evtx_test_data_registry_cell_size(
			                             4 + ( 8 * sub_key_count ) ) ) );

			sub_key_list_data = &( file_data[ 4096 + sub_key_list_area_offset[ key_index ] + 4 ] );

			memory_copy(
			 sub_key_list_data,
			 "lf",
			 2 );

			byte_stream_copy_from_uint16_little_endian(
			 &( sub_key_list_data[ 2 ] ),
			 (uint16_t) sub_key_count );

			for( sub_key_index = 0;
			     sub_key_index < sub_key_count;
			     sub_key_index++ )
			{
				byte_stream_copy_from_uint32_little_endian(
				 &( sub_key_list_data[ 4 + ( sub_key_index * 8 ) ] ),
				 (uint32_t) key_area_offset[ (size_t) evtx_test_data_registry_key_sub_keys[ sub_key_list_position + sub_key_index ] ] );
			}
			sub_key_list_position += sub_key_count;
		}
	}
	/* Values list cells
	 */
	value_position = 0;

	for( key_index = 0;
	     key_index < (size_t) EVTX_TEST_DATA_REGISTRY_NUMBER_OF_KEYS;
	     key_index++ )
	{
		value_count = (size_t) evtx_test_data_registry_key_value_counts[ key_index ];

		if( value_count > 0 )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( file_data[ 4096 + values_list_area_offset[ key_index ] ] ),
			 (uint32_t) ( 0 - (int32_t) evtx_test_data_registry_cell_size(
			                             4 * value_count ) ) );

			values_list_data = &( file_data[ 4096 + values_list_area_offset[ key_index ] + 4 ] );

			for( value_index = 0;
			     value_index < value_count;
			     value_index++ )
			{
				byte_stream_copy_from_uint32_little_endian(
				 &( values_list_data[ value_index * 4 ] ),
				 (uint32_t) value_key_area_offset[ (size_t) evtx_test_data_registry_key_values[ value_position + value_index ] ] );
			}
			value_position += value_count;
		}
	}
	/* Value key cells and value data cells
	 */
	for( value_index = 0;
	     value_index < (size_t) EVTX_TEST_DATA_REGISTRY_NUMBER_OF_VALUES;
	     value_index++ )
	{
		name_length = narrow_string_length(
		               evtx_test_data_registry_value_names[ value_index ] );

		string_length = 0;

		if( evtx_test_data_registry_value_strings[ value_index ] != NULL )
		{
			string_length = narrow_string_length(
			                 evtx_test_data_registry_value_strings[ value_index ] );
		}
		inline_size = evtx_test_data_registry_value_inline_sizes[ value_index ];

		byte_stream_copy_from_uint32_little_endian(
		 &( file_data[ 4096 + value_key_area_offset[ value_index ] ] ),
		 (uint32_t) ( 0 - (int32_t) evtx_test_data_registry_cell_size(
		                             20 + name_length ) ) );

		value_key_data = &( file_data[ 4096 + value_key_area_offset[ value_index ] + 4 ] );

		memory_copy(
		 value_key_data,
		 "vk",
		 2 );

		byte_stream_copy_from_uint16_little_endian(
		 &( value_key_data[ 2 ] ),
		 (uint16_t) name_length );

		if( inline_size > 0 )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( value_key_data[ 4 ] ),
			 (uint32_t) ( 0x80000000UL | (uint32_t) inline_size ) );

			byte_stream_copy_from_uint32_little_endian(
			 &( value_key_data[ 8 ] ),
			 evtx_test_data_registry_value_inline_data[ value_index ] );
		}
		else
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( value_key_data[ 4 ] ),
			 (uint32_t) ( 2 * string_length ) );

			byte_stream_copy_from_uint32_little_endian(
			 &( value_key_data[ 8 ] ),
			 (uint32_t) value_data_area_offset[ value_index ] );

			byte_stream_copy_from_uint32_little_endian(
			 &( file_data[ 4096 + value_data_area_offset[ value_index ] ] ),
			 (uint32_t) ( 0 - (int32_t) evtx_test_data_registry_cell_size(
			                             2 * string_length ) ) );

			value_data = &( file_data[ 4096 + value_data_area_offset[ value_index ] + 4 ] );

			for( string_index = 0;
			     string_index < string_length;
			     string_index++ )
			{
				byte_stream_copy_from_uint16_little_endian(
				 &( value_data[ string_index * 2 ] ),
				 (uint16_t) (uint8_t) evtx_test_data_registry_value_strings[ value_index ][ string_index ] );
			}
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( value_key_data[ 12 ] ),
		 evtx_test_data_registry_value_types[ value_index ] );

		byte_stream_copy_from_uint16_little_endian(
		 &( value_key_data[ 16 ] ),
		 (uint16_t) 0x0001 );

		memory_copy(
		 &( value_key_data[ 20 ] ),
		 evtx_test_data_registry_value_names[ value_index ],
		 name_length );
	}
	*file_size = file_data_size;

	return( file_data );
}
/*
 * Generates a synthetic registry file (hive) image with a root key that has
 * a single sub key and a root key name that matches the pattern used by
 * Windows 2000, XP and 2003
 *
 * Returns a pointer to the generated image or NULL on error
 */
uint8_t *evtx_test_data_generate_registry_file_variant(
          size_t *file_size,
          libcerror_error_t **error )
{
	static char *function = "evtx_test_data_generate_registry_file_variant";
	uint8_t *file_data    = NULL;
	size_t file_data_size = 0;
	size_t bin_area_size  = 0;
	size_t cursor         = 0;
	size_t root_key_offset = 0;
	size_t sub_key_list_offset = 0;
	size_t sub_key_offset = 0;
	size_t calculated_xor32_checksum = 0;
	size_t checksum_offset       = 0;
	size_t name_length           = 0;
	size_t sub_key_name_length   = 0;
	uint8_t *named_key_data      = NULL;
	uint8_t *sub_key_list_data   = NULL;
	uint8_t *sub_key_data        = NULL;
	uint32_t value_32bit         = 0;

	if( file_size == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file size.",
		 function );

		return( NULL );
	}
	/* Compute the cell offsets
	 */
	cursor = 32;

	root_key_offset    = cursor;
	name_length        = 12;

	cursor += evtx_test_data_registry_cell_size(
	           76 + name_length );

	sub_key_list_offset = cursor;

	cursor += evtx_test_data_registry_cell_size(
	           4 + 8 );

	sub_key_offset = cursor;
	sub_key_name_length = 7;

	cursor += evtx_test_data_registry_cell_size(
	           76 + sub_key_name_length );

	bin_area_size = cursor;

	file_data_size = 4096 + bin_area_size;

	file_data = memory_allocate(
	             file_data_size );

	if( file_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create registry file data.",
		 function );

		return( NULL );
	}
	if( memory_set(
	     file_data,
	     0,
	     file_data_size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear registry file data.",
		 function );

		memory_free(
		 file_data );

		return( NULL );
	}
	/* Base block
	 */
	memory_copy(
	 file_data,
	 "regf",
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 8 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x14 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x18 ] ),
	 (uint32_t) 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x20 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x24 ] ),
	 (uint32_t) root_key_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x28 ] ),
	 (uint32_t) bin_area_size );

	for( checksum_offset = 0;
	     checksum_offset < 508;
	     checksum_offset += 4 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( file_data[ checksum_offset ] ),
		 value_32bit );

		calculated_xor32_checksum ^= value_32bit;
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 508 ] ),
	 (uint32_t) calculated_xor32_checksum );

	/* Hive bin header
	 */
	memory_copy(
	 &( file_data[ 4096 ] ),
	 "hbin",
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4100 ] ),
	 (uint32_t) 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4104 ] ),
	 (uint32_t) bin_area_size );

	/* Root named key cell
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4096 + root_key_offset ] ),
	 (uint32_t) ( 0 - (int32_t) evtx_test_data_registry_cell_size(
	                             76 + name_length ) ) );

	named_key_data = &( file_data[ 4096 + root_key_offset + 4 ] );

	memory_copy(
	 named_key_data,
	 "nk",
	 2 );

	byte_stream_copy_from_uint16_little_endian(
	 &( named_key_data[ 2 ] ),
	 (uint16_t) 0x0020 );

	byte_stream_copy_from_uint32_little_endian(
	 &( named_key_data[ 0x10 ] ),
	 (uint32_t) 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( named_key_data[ 0x14 ] ),
	 (uint32_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( named_key_data[ 0x1C ] ),
	 (uint32_t) sub_key_list_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( named_key_data[ 0x24 ] ),
	 (uint32_t) 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( named_key_data[ 0x28 ] ),
	 (uint32_t) 0xffffffff );

	byte_stream_copy_from_uint32_little_endian(
	 &( named_key_data[ 0x2C ] ),
	 (uint32_t) 0xffffffff );

	byte_stream_copy_from_uint32_little_endian(
	 &( named_key_data[ 0x30 ] ),
	 (uint32_t) 0xffffffff );

	byte_stream_copy_from_uint16_little_endian(
	 &( named_key_data[ 0x48 ] ),
	 (uint16_t) name_length );

	memory_copy(
	 &( named_key_data[ 0x4C ] ),
	 "$$$PROTO.HIV",
	 name_length );

	/* Sub key list cell
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4096 + sub_key_list_offset ] ),
	 (uint32_t) ( 0 - (int32_t) evtx_test_data_registry_cell_size(
	                             4 + 8 ) ) );

	sub_key_list_data = &( file_data[ 4096 + sub_key_list_offset + 4 ] );

	memory_copy(
	 sub_key_list_data,
	 "lf",
	 2 );

	byte_stream_copy_from_uint16_little_endian(
	 &( sub_key_list_data[ 2 ] ),
	 (uint16_t) 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( sub_key_list_data[ 4 ] ),
	 (uint32_t) sub_key_offset );

	/* Sub key named key cell
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 4096 + sub_key_offset ] ),
	 (uint32_t) ( 0 - (int32_t) evtx_test_data_registry_cell_size(
	                             76 + sub_key_name_length ) ) );

	sub_key_data = &( file_data[ 4096 + sub_key_offset + 4 ] );

	memory_copy(
	 sub_key_data,
	 "nk",
	 2 );

	byte_stream_copy_from_uint16_little_endian(
	 &( sub_key_data[ 2 ] ),
	 (uint16_t) 0x0020 );

	byte_stream_copy_from_uint32_little_endian(
	 &( sub_key_data[ 0x10 ] ),
	 (uint32_t) root_key_offset );

	byte_stream_copy_from_uint32_little_endian(
	 &( sub_key_data[ 0x14 ] ),
	 (uint32_t) 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( sub_key_data[ 0x1C ] ),
	 (uint32_t) 0xffffffff );

	byte_stream_copy_from_uint32_little_endian(
	 &( sub_key_data[ 0x24 ] ),
	 (uint32_t) 0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( sub_key_data[ 0x28 ] ),
	 (uint32_t) 0xffffffff );

	byte_stream_copy_from_uint32_little_endian(
	 &( sub_key_data[ 0x2C ] ),
	 (uint32_t) 0xffffffff );

	byte_stream_copy_from_uint32_little_endian(
	 &( sub_key_data[ 0x30 ] ),
	 (uint32_t) 0xffffffff );

	byte_stream_copy_from_uint16_little_endian(
	 &( sub_key_data[ 0x48 ] ),
	 (uint16_t) sub_key_name_length );

	memory_copy(
	 &( sub_key_data[ 0x4C ] ),
	 "TestKey",
	 sub_key_name_length );

	*file_size = file_data_size;

	return( file_data );
}
/* The compiled manifest (CRIM) data of the WEVT_TEMPLATE resource
 * Used by the synthetic PE file generated by evtx_test_data_generate_pe_file
 * The data is a compiled Windows event message manifest used as a test vector
 */
static const uint8_t evtx_test_data_wevt_template_crim_data[ 538 ] = {
	0x43, 0x52, 0x49, 0x4d, 0x18, 0x02, 0x00, 0x00, 0x03, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00,
	0xbc, 0x3b, 0x88, 0x67, 0x92, 0xd5, 0x02, 0x4d, 0x8e, 0x29, 0x66, 0x90, 0x7f, 0xcb, 0x07, 0xd6,
	0x24, 0x00, 0x00, 0x00, 0x57, 0x45, 0x56, 0x54, 0xf4, 0x01, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x06, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x8c, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0xa4, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xb0, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0xbc, 0x01, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0xc8, 0x01, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
	0xd8, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x54, 0x54, 0x42, 0x4c,
	0x18, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x54, 0x45, 0x4d, 0x50, 0x0c, 0x01, 0x00, 0x00,
	0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x5c, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0xd8, 0x35, 0x02, 0x92, 0x3f, 0x4d, 0x1d, 0x56, 0x53, 0xb7, 0xb5, 0x2e, 0xd9, 0xb4, 0x7a, 0x5a,
	0x0f, 0x01, 0x01, 0x00, 0x01, 0xff, 0xff, 0x90, 0x00, 0x00, 0x00, 0x44, 0x82, 0x09, 0x00, 0x45,
	0x00, 0x76, 0x00, 0x65, 0x00, 0x6e, 0x00, 0x74, 0x00, 0x44, 0x00, 0x61, 0x00, 0x74, 0x00, 0x61,
	0x00, 0x00, 0x00, 0x02, 0x41, 0xff, 0xff, 0x33, 0x00, 0x00, 0x00, 0x8a, 0x6f, 0x04, 0x00, 0x44,
	0x00, 0x61, 0x00, 0x74, 0x00, 0x61, 0x00, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x06, 0x4b, 0x95,
	0x04, 0x00, 0x4e, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x00, 0x00, 0x05, 0x01, 0x04, 0x00,
	0x6e, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x02, 0x0d, 0x00, 0x00, 0x01, 0x04, 0x41, 0xff,
	0xff, 0x35, 0x00, 0x00, 0x00, 0x8a, 0x6f, 0x04, 0x00, 0x44, 0x00, 0x61, 0x00, 0x74, 0x00, 0x61,
	0x00, 0x00, 0x00, 0x1d, 0x00, 0x00, 0x00, 0x06, 0x4b, 0x95, 0x04, 0x00, 0x4e, 0x00, 0x61, 0x00,
	0x6d, 0x00, 0x65, 0x00, 0x00, 0x00, 0x05, 0x01, 0x05, 0x00, 0x76, 0x00, 0x61, 0x00, 0x6c, 0x00,
	0x75, 0x00, 0x65, 0x00, 0x02, 0x0d, 0x01, 0x00, 0x07, 0x04, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x84, 0x01, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x94, 0x01, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x6e, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x65, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x76, 0x00, 0x61, 0x00, 0x6c, 0x00, 0x75, 0x00,
	0x65, 0x00, 0x00, 0x00, 0x4f, 0x50, 0x43, 0x4f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x4c, 0x45, 0x56, 0x4c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x54, 0x41, 0x53, 0x4b,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4b, 0x45, 0x59, 0x57, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x45, 0x56, 0x4e, 0x54, 0x40, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0xb0, 0x98, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* The UTF-16LE formatted name of the WEVT_TEMPLATE resource
 */
static const uint8_t evtx_test_data_wevt_template_resource_name[ 26 ] = {
	0x57, 0x00, 0x45, 0x00, 0x56, 0x00, 0x54, 0x00,
	0x5f, 0x00, 0x54, 0x00, 0x45, 0x00, 0x4d, 0x00,
	0x50, 0x00, 0x4c, 0x00, 0x41, 0x00, 0x54, 0x00,
	0x45, 0x00
};

/* The message string data of the message table resource
 * Consists of the UTF-16LE formatted string "A test value"
 * followed by a carriage return, a line feed and 4 NUL bytes
 */
static const uint8_t evtx_test_data_message_table_string_data[ 32 ] = {
	0x41, 0x00, 0x20, 0x00, 0x74, 0x00, 0x65, 0x00,
	0x73, 0x00, 0x74, 0x00, 0x20, 0x00, 0x76, 0x00,
	0x61, 0x00, 0x6c, 0x00, 0x75, 0x00, 0x65, 0x00,
	0x0d, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* The UTF-16LE formatted name of the MUI resource
 */
static const uint8_t evtx_test_data_mui_resource_name[ 6 ] = {
	0x4d, 0x00, 0x55, 0x00, 0x49, 0x00
};

/* Generates a synthetic PE file with a resource section
 * Returns the allocated file data or NULL on error
 */
uint8_t *evtx_test_data_generate_pe_file(
          size_t *file_size,
          libcerror_error_t **error )
{
	static char *function          = "evtx_test_data_generate_pe_file";
	uint8_t *file_data             = NULL;
	uint8_t *resource_section_data = NULL;
	size_t file_data_size          = 0;

	if( file_size == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file size.",
		 function );

		return( NULL );
	}
	/* The file layout
	 * 0x0000: DOS header
	 * 0x0080: PE signature, COFF file header, optional header, section table
	 * 0x0200: .rsrc section data
	 */
	file_data_size = 0x00000800;

	file_data = memory_allocate(
	             file_data_size );

	if( file_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create file data.",
		 function );

		return( NULL );
	}
	memory_set(
	 file_data,
	 0,
	 file_data_size );

	resource_section_data = &( file_data[ 0x00000200 ] );

	/* DOS header
	 */
	file_data[ 0x00000000 ] = 'M';
	file_data[ 0x00000001 ] = 'Z';

	/* libexe only reads the extended header offset when the relocation table
	 * offset value is 0x40 or greater
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 0x00000018 ] ),
	 (uint32_t) 0x0040 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0000003C ] ),
	 (uint32_t) 0x00000080 );

	/* PE signature
	 */
	file_data[ 0x00000080 ] = 'P';
	file_data[ 0x00000081 ] = 'E';

	/* COFF file header
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 0x00000084 ] ),
	 (uint32_t) 0x014C );

	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 0x00000086 ] ),
	 (uint32_t) 0x0001 );

	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 0x00000094 ] ),
	 (uint32_t) 0x00E0 );

	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 0x00000096 ] ),
	 (uint32_t) 0x2102 );

	/* Optional header
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( file_data[ 0x00000098 ] ),
	 (uint32_t) 0x010B );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x000000B4 ] ),
	 (uint32_t) 0x10000000 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x000000B8 ] ),
	 (uint32_t) 0x00001000 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x000000BC ] ),
	 (uint32_t) 0x00000200 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x000000D0 ] ),
	 (uint32_t) 0x00002000 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x000000D4 ] ),
	 (uint32_t) 0x00000200 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x000000F4 ] ),
	 (uint32_t) 0x00000010 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x00000108 ] ),
	 (uint32_t) 0x00001000 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0000010C ] ),
	 (uint32_t) 0x00000600 );

	/* .rsrc section header
	 */
	file_data[ 0x00000178 ] = '.';
	file_data[ 0x00000179 ] = 'r';
	file_data[ 0x0000017A ] = 's';
	file_data[ 0x0000017B ] = 'r';
	file_data[ 0x0000017C ] = 'c';

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x00000180 ] ),
	 (uint32_t) 0x00000600 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x00000184 ] ),
	 (uint32_t) 0x00001000 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x00000188 ] ),
	 (uint32_t) 0x00000600 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0000018C ] ),
	 (uint32_t) 0x00000200 );

	byte_stream_copy_from_uint32_little_endian(
	 &( file_data[ 0x0000019C ] ),
	 (uint32_t) 0x40000040 );

	/* The resource section data
	 *
	 * The resource tree consists of a root node with a named WEVT_TEMPLATE
	 * resource, a named MUI resource and a MESSAGE_TABLE (0x0b) type
	 * resource. Each resource is organized as: type node -> identifier node
	 * -> language node (1033) -> data
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x0000000C ] ),
	 (uint32_t) 0x0002 );

	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x0000000E ] ),
	 (uint32_t) 0x0001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000010 ] ),
	 (uint32_t) 0x80000100 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000014 ] ),
	 (uint32_t) 0x80000040 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000018 ] ),
	 (uint32_t) 0x0000000B );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x0000001C ] ),
	 (uint32_t) 0x800000A0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000020 ] ),
	 (uint32_t) 0x80000120 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000024 ] ),
	 (uint32_t) 0x80000128 );

	/* The WEVT_TEMPLATE resource type node
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x0000004E ] ),
	 (uint32_t) 0x0001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000050 ] ),
	 (uint32_t) 0x00000001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000054 ] ),
	 (uint32_t) 0x80000070 );

	/* The WEVT_TEMPLATE resource identifier node
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x0000007E ] ),
	 (uint32_t) 0x0001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000080 ] ),
	 (uint32_t) 0x00000409 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000084 ] ),
	 (uint32_t) 0x00000090 );

	/* The WEVT_TEMPLATE resource data descriptor
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000090 ] ),
	 (uint32_t) 0x00001220 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000094 ] ),
	 (uint32_t) (sizeof( evtx_test_data_wevt_template_crim_data ) / sizeof( uint8_t )) );

	/* The MESSAGE_TABLE resource type node
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x000000AE ] ),
	 (uint32_t) 0x0001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000000B0 ] ),
	 (uint32_t) 0x00000001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000000B4 ] ),
	 (uint32_t) 0x800000C0 );

	/* The MESSAGE_TABLE resource identifier node
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x000000CE ] ),
	 (uint32_t) 0x0001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000000D0 ] ),
	 (uint32_t) 0x00000409 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000000D4 ] ),
	 (uint32_t) 0x000000E0 );

	/* The MESSAGE_TABLE resource data descriptor
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000000E0 ] ),
	 (uint32_t) 0x00001440 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000000E4 ] ),
	 (uint32_t) 0x00000034 );

	/* The MUI resource type node
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x00000136 ] ),
	 (uint32_t) 0x0001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000138 ] ),
	 (uint32_t) 0x00000001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x0000013C ] ),
	 (uint32_t) 0x80000140 );

	/* The MUI resource identifier node
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x0000014E ] ),
	 (uint32_t) 0x0001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000150 ] ),
	 (uint32_t) 0x00000409 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000154 ] ),
	 (uint32_t) 0x00000158 );

	/* The MUI resource data descriptor
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000158 ] ),
	 (uint32_t) 0x00001180 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x0000015C ] ),
	 (uint32_t) 0x000000A0 );

	/* The name of the MUI resource
	 * Consists of the number of characters and the UTF-16LE formatted name
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x00000120 ] ),
	 (uint32_t) 3 );

	memory_copy(
	 &( resource_section_data[ 0x00000122 ] ),
	 evtx_test_data_mui_resource_name,
	 (sizeof( evtx_test_data_mui_resource_name ) / sizeof( uint8_t )) );

	/* The MUI resource data
	 * Consists of the MUI header, the value data offset and size pairs and
	 * the value data
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000180 ] ),
	 (uint32_t) 0xfecdfecd );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000184 ] ),
	 (uint32_t) 0x000000A0 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000188 ] ),
	 (uint32_t) 0x00000001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000190 ] ),
	 (uint32_t) 0x00000001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000001D4 ] ),
	 (uint32_t) 0x00000084 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000001D8 ] ),
	 (uint32_t) 0x00000004 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000001DC ] ),
	 (uint32_t) 0x00000088 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000001E0 ] ),
	 (uint32_t) 0x00000003 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000001E4 ] ),
	 (uint32_t) 0x0000008B );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000001E8 ] ),
	 (uint32_t) 0x00000004 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000001EC ] ),
	 (uint32_t) 0x0000008F );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x000001F0 ] ),
	 (uint32_t) 0x00000004 );

	memory_copy(
	 &( resource_section_data[ 0x00000204 ] ),
	 "main",
	 4 );

	memory_copy(
	 &( resource_section_data[ 0x00000208 ] ),
	 "mui",
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x0000020B ] ),
	 (uint32_t) 0x006e0065 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x0000020F ] ),
	 (uint32_t) 0x006e0065 );

	/* The name of the WEVT_TEMPLATE resource
	 * Consists of the number of characters and the UTF-16LE formatted name
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x00000100 ] ),
	 (uint32_t) 13 );

	memory_copy(
	 &( resource_section_data[ 0x00000102 ] ),
	 evtx_test_data_wevt_template_resource_name,
	 (sizeof( evtx_test_data_wevt_template_resource_name ) / sizeof( uint8_t )) );

	/* The WEVT_TEMPLATE resource data
	 */
	memory_copy(
	 &( resource_section_data[ 0x00000220 ] ),
	 evtx_test_data_wevt_template_crim_data,
	 (sizeof( evtx_test_data_wevt_template_crim_data ) / sizeof( uint8_t )) );

	/* The MESSAGE_TABLE resource data
	 * Consists of the number of message entry descriptors, a descriptor
	 * for the message identifier 1 and the message string data
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000440 ] ),
	 (uint32_t) 0x00000001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000444 ] ),
	 (uint32_t) 0x00000001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x00000448 ] ),
	 (uint32_t) 0x00000001 );

	byte_stream_copy_from_uint32_little_endian(
	 &( resource_section_data[ 0x0000044C ] ),
	 (uint32_t) 0x00000010 );

	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x00000450 ] ),
	 (uint32_t) 0x0024 );

	byte_stream_copy_from_uint16_little_endian(
	 &( resource_section_data[ 0x00000452 ] ),
	 (uint32_t) 0x0001 );

	memory_copy(
	 &( resource_section_data[ 0x00000454 ] ),
	 evtx_test_data_message_table_string_data,
	 (sizeof( evtx_test_data_message_table_string_data ) / sizeof( uint8_t )) );

	*file_size = file_data_size;

	return( file_data );
}

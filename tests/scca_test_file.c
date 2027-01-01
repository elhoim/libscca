/*
 * Library file type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "scca_test_data.h"
#include "scca_test_functions.h"
#include "scca_test_getopt.h"
#include "scca_test_libbfio.h"
#include "scca_test_libcerror.h"
#include "scca_test_libfcache.h"
#include "scca_test_libfdata.h"
#include "scca_test_libscca.h"
#include "scca_test_macros.h"
#include "scca_test_memory.h"

#include "../libscca/libscca_file.h"
#include "../libscca/libscca_compressed_block.h"
#include "../libscca/libscca_file_metrics.h"
#include "../libscca/libscca_volume_information.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make scca_test_file generate verbose output
#define SCCA_TEST_FILE_VERBOSE
 */

#if !defined( LIBSCCA_HAVE_BFIO )

LIBSCCA_EXTERN \
int libscca_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBSCCA_EXTERN \
int libscca_file_open_file_io_handle(
     libscca_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libscca_error_t **error );

#endif /* !defined( LIBSCCA_HAVE_BFIO ) */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int scca_test_file_open_source(
     libscca_file_t **file,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "scca_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libscca_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
	result = libscca_file_open_file_io_handle(
	          *file,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libscca_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int scca_test_file_close_source(
     libscca_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "scca_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libscca_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libscca_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libscca_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libscca_file_t *file            = NULL;
	int result                      = 0;

#if defined( HAVE_SCCA_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_initialize(
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file = (libscca_file_t *) 0x12345678UL;

	result = libscca_file_initialize(
	          &file,
	          &error );

	file = NULL;

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SCCA_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libscca_file_initialize with malloc failing
		 */
		scca_test_malloc_attempts_before_fail = test_number;

		result = libscca_file_initialize(
		          &file,
		          &error );

		if( scca_test_malloc_attempts_before_fail != -1 )
		{
			scca_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libscca_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			SCCA_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libscca_file_initialize with memset failing
		 */
		scca_test_memset_attempts_before_fail = test_number;

		result = libscca_file_initialize(
		          &file,
		          &error );

		if( scca_test_memset_attempts_before_fail != -1 )
		{
			scca_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libscca_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			SCCA_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libscca_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libscca_file_free function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libscca_file_free(
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_open function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libscca_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = scca_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libscca_file_open(
	          file,
	          narrow_source,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_open(
	          NULL,
	          narrow_source,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open(
	          file,
	          NULL,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open(
	          file,
	          narrow_source,
	          -1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libscca_file_open(
	          file,
	          narrow_source,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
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
		libscca_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libscca_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libscca_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = scca_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libscca_file_open_wide(
	          file,
	          wide_source,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_open_wide(
	          NULL,
	          wide_source,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_wide(
	          file,
	          NULL,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_wide(
	          file,
	          wide_source,
	          -1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libscca_file_open_wide(
	          file,
	          wide_source,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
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
		libscca_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libscca_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libscca_file_t *file             = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          -1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	SCCA_TEST_ASSERT_IS_NULL(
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
		libscca_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libscca_file_close function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libscca_file_close(
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_open and libscca_file_close functions
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libscca_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libscca_file_open_wide(
	          file,
	          source,
	          LIBSCCA_OPEN_READ,
	          &error );
#else
	result = libscca_file_open(
	          file,
	          source,
	          LIBSCCA_OPEN_READ,
	          &error );
#endif

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_close(
	          file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libscca_file_open_wide(
	          file,
	          source,
	          LIBSCCA_OPEN_READ,
	          &error );
#else
	result = libscca_file_open(
	          file,
	          source,
	          LIBSCCA_OPEN_READ,
	          &error );
#endif

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_close(
	          file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	SCCA_TEST_ASSERT_IS_NULL(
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
		libscca_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

/* Tests the libscca_file_open_read function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_open_read(
     void )
{
	uint8_t invalid_data[ 16 ]       = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	int variants[ 6 ]                = {
		SCCA_TEST_PREFETCH_VARIANT_V17,
		SCCA_TEST_PREFETCH_VARIANT_V23,
		SCCA_TEST_PREFETCH_VARIANT_V26,
		SCCA_TEST_PREFETCH_VARIANT_V30_1,
		SCCA_TEST_PREFETCH_VARIANT_V30_2,
		SCCA_TEST_PREFETCH_VARIANT_V31 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libscca_file_t *file             = NULL;
	uint8_t *file_data               = NULL;
	size_t file_data_size            = 0;
	int compressed                   = 0;
	int result                       = 0;
	int variant_index                = 0;

	/* Test regular cases for all format variants (uncompressed and compressed)
	 */
	for( variant_index = 0;
	     variant_index < 6;
	     variant_index++ )
	{
		for( compressed = 0;
		     compressed <= 1;
		     compressed++ )
		{
			if( ( compressed != 0 )
			 && ( variants[ variant_index ] != SCCA_TEST_PREFETCH_VARIANT_V30_1 ) )
			{
				continue;
			}
			file_data = scca_test_data_generate_prefetch_file(
			             variants[ variant_index ],
			             compressed,
			             &file_data_size,
			             &error );

			SCCA_TEST_ASSERT_IS_NOT_NULL(
			 "file_data",
			 file_data );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = scca_test_open_file_io_handle(
			          &file_io_handle,
			          file_data,
			          file_data_size,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libscca_file_initialize(
			          &file,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libscca_file_open_file_io_handle(
			          file,
			          file_io_handle,
			          LIBSCCA_OPEN_READ,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libscca_file_close(
			          file,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libscca_file_free(
			          &file,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = scca_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			memory_free(
			 file_data );

			file_data = NULL;
		}
	}
	/* Test error cases
	 */
	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V17,
	             0,
	             &file_data_size,
	             &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with metrics_array_offset out of bounds
	 */
	file_data[ 84 ] = 0xff;
	file_data[ 85 ] = 0x7f;

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_data_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	/* Test with trace_chain_array_offset, filename_strings_offset, volumes_information_offset == 0
	 */
	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V17,
	             0,
	             &file_data_size,
	             &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	file_data[ 84 + 8 ]  = 0;
	file_data[ 84 + 9 ]  = 0;
	file_data[ 84 + 16 ] = 0;
	file_data[ 84 + 17 ] = 0;
	file_data[ 84 + 24 ] = 0;
	file_data[ 84 + 25 ] = 0;

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_data_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_close(
	          file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	/* Test with trace_chain_array_offset out of bounds
	 */
	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V17,
	             0,
	             &file_data_size,
	             &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	file_data[ 84 + 8 ] = 0xff;
	file_data[ 84 + 9 ] = 0x7f;

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_data_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	/* Test with filename_strings_offset and volumes_information_offset out of bounds
	 */
	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V17,
	             0,
	             &file_data_size,
	             &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	file_data[ 84 + 16 ] = 0xff;
	file_data[ 84 + 17 ] = 0x7f;

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_data_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	/* Test with volumes_information_offset out of bounds
	 */
	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V17,
	             0,
	             &file_data_size,
	             &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	file_data[ 84 + 24 ] = 0xff;
	file_data[ 84 + 25 ] = 0x7f;

	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_data_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 file_data );

	file_data = NULL;

	/* Test invalid data and access flag error cases
	 */
	result = scca_test_open_file_io_handle(
	          &file_io_handle,
	          invalid_data,
	          16,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBSCCA_ACCESS_FLAG_WRITE,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_read(
	          (libscca_internal_file_t *) file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_read(
	          (libscca_internal_file_t *) file,
	          file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = scca_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SCCA_TEST_ASSERT_IS_NULL(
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
		libscca_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

/* Tests opening a file from data with patched section offsets and sizes
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_open_read_patched_data(
     void )
{
	/* Patches of a version 17 file: 2 offset and value pairs, the expected error
	 * domain and code, where 0 represents that the open succeeds, and the expected
	 * number of filenames and volumes
	 */
	uint32_t patches[ 15 ][ 8 ] = {
		/* No filename strings and volumes information offsets */
		{ 84 + 16, 0, 84 + 24, 0, 0, 0, 0, 0 },
		/* No volumes information offset */
		{ 84 + 24, 0, 84 + 24, 0, 0, 0, 2, 0 },
		/* No metrics array offset */
		{ 84 + 0, 0, 84 + 0, 0, 0, 0, 2, 1 },
		/* Invalid file header signature, detected before the file header is read */
		{ 4, 0, 4, 0, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_UNSUPPORTED_VALUE, 0, 0 },
		/* Unsupported format version */
		{ 0, 18, 0, 18, LIBCERROR_ERROR_DOMAIN_ARGUMENTS, LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE, 0, 0 },
		/* Metrics array offset before end of file information */
		{ 84 + 0, 1, 84 + 0, 1, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Number of file metrics entries out of bounds */
		{ 84 + 4, 0x00ffffffUL, 84 + 4, 0x00ffffffUL, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Trace chain array offset before end of metrics array */
		{ 84 + 8, 1, 84 + 8, 1, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Filename strings offset before end of metrics array */
		{ 84 + 8, 0, 84 + 16, 160, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Filename strings size exceeds volumes information offset, the strings
		 * are 120 bytes of size
		 */
		{ 84 + 20, 122, 84 + 20, 122, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Filename strings size exceeds the file size, without volumes information */
		{ 84 + 20, 0x1000, 84 + 24, 0, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Filename strings size of 0 */
		{ 84 + 20, 0, 84 + 20, 0, LIBCERROR_ERROR_DOMAIN_ARGUMENTS, LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Volumes information offset exceeds the file size */
		{ 84 + 24, 0x1000, 84 + 24, 0x1000, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Volumes information size exceeds the file size */
		{ 84 + 32, 0x1000, 84 + 32, 0x1000, LIBCERROR_ERROR_DOMAIN_RUNTIME, LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 },
		/* Number of volumes of 0 */
		{ 84 + 28, 0, 84 + 28, 0, LIBCERROR_ERROR_DOMAIN_ARGUMENTS, LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS, 0, 0 } };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libscca_file_t *file             = NULL;
	uint8_t *file_data               = NULL;
	size_t file_data_size            = 0;
	int number_of_filenames          = 0;
	int number_of_volumes            = 0;
	int patch_index                  = 0;
	int result                       = 0;

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( patch_index = 0;
	     patch_index < 15;
	     patch_index++ )
	{
		file_data = scca_test_data_generate_prefetch_file(
		             SCCA_TEST_PREFETCH_VARIANT_V17,
		             0,
		             &file_data_size,
		             &error );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "file_data",
		 file_data );

		byte_stream_copy_from_uint32_little_endian(
		 &( file_data[ patches[ patch_index ][ 0 ] ] ),
		 patches[ patch_index ][ 1 ] );

		byte_stream_copy_from_uint32_little_endian(
		 &( file_data[ patches[ patch_index ][ 2 ] ] ),
		 patches[ patch_index ][ 3 ] );

		result = scca_test_open_file_io_handle(
		          &file_io_handle,
		          file_data,
		          file_data_size,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libscca_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBSCCA_OPEN_READ,
		          &error );

		if( patches[ patch_index ][ 4 ] == 0 )
		{
			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libscca_file_get_number_of_filenames(
			          file,
			          &number_of_filenames,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "number_of_filenames",
			 number_of_filenames,
			 (int) patches[ patch_index ][ 6 ] );

			result = libscca_file_get_number_of_volumes(
			          file,
			          &number_of_volumes,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "number_of_volumes",
			 number_of_volumes,
			 (int) patches[ patch_index ][ 7 ] );

			result = libscca_file_close(
			          file,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			result = libcerror_error_matches(
			          error,
			          (int) patches[ patch_index ][ 4 ],
			          (int) patches[ patch_index ][ 5 ] );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			libcerror_error_free(
			 &error );
		}
		result = scca_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 file_data );

		file_data = NULL;
	}
	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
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
		libscca_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

/* Tests opening and closing a file with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_open_file_io_handle_with_io_errors(
     void )
{
	int operations[ 5 ]              = {
		SCCA_TEST_FILE_IO_OPERATION_OPEN,
		SCCA_TEST_FILE_IO_OPERATION_READ,
		SCCA_TEST_FILE_IO_OPERATION_SEEK,
		SCCA_TEST_FILE_IO_OPERATION_IS_OPEN,
		SCCA_TEST_FILE_IO_OPERATION_GET_SIZE };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libscca_file_t *file             = NULL;
	uint8_t *file_data               = NULL;
	size_t file_data_size            = 0;
	int attempt                      = 0;
	int compressed                   = 0;
	int has_failed                   = 0;
	int number_of_failures           = 0;
	int number_of_filenames          = 0;
	int number_of_volumes            = 0;
	int operation_index              = 0;
	int result                       = 0;

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( compressed = 0;
	     compressed <= 1;
	     compressed++ )
	{
		file_data = scca_test_data_generate_prefetch_file(
		             SCCA_TEST_PREFETCH_VARIANT_V30_1,
		             compressed,
		             &file_data_size,
		             &error );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "file_data",
		 file_data );

		for( operation_index = 0;
		     operation_index < 5;
		     operation_index++ )
		{
			number_of_failures = 0;

			/* Fail every call of the operation in turn until the open succeeds
			 */
			for( attempt = 0;
			     attempt < 256;
			     attempt++ )
			{
				result = scca_test_initialize_failing_file_io_handle(
				          &file_io_handle,
				          file_data,
				          file_data_size,
				          &error );

				SCCA_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				scca_test_file_io_failing_operation    = operations[ operation_index ];
				scca_test_file_io_attempts_before_fail = attempt;

				result = libscca_file_open_file_io_handle(
				          file,
				          file_io_handle,
				          LIBSCCA_OPEN_READ,
				          &error );

				has_failed = ( scca_test_file_io_attempts_before_fail == -1 );

				scca_test_file_io_failing_operation    = SCCA_TEST_FILE_IO_OPERATION_NONE;
				scca_test_file_io_attempts_before_fail = -1;

				if( has_failed != 0 )
				{
					number_of_failures++;

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					SCCA_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );

					/* A file IO handle opened by the library was closed again
					 */
					result = libbfio_handle_is_open(
					          file_io_handle,
					          &error );

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );

					/* The values that were read before the failure were removed
					 */
					result = libscca_file_get_number_of_filenames(
					          file,
					          &number_of_filenames,
					          &error );

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "number_of_filenames",
					 number_of_filenames,
					 0 );

					result = libscca_file_get_number_of_volumes(
					          file,
					          &number_of_volumes,
					          &error );

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "number_of_volumes",
					 number_of_volumes,
					 0 );

					result = libscca_file_close(
					          file,
					          &error );

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					libcerror_error_free(
					 &error );
				}
				else
				{
					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					SCCA_TEST_ASSERT_IS_NULL(
					 "error",
					 error );

					result = libscca_file_close(
					          file,
					          &error );

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				result = libbfio_handle_free(
				          &file_io_handle,
				          &error );

				SCCA_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( has_failed == 0 )
				{
					break;
				}
			}
			SCCA_TEST_ASSERT_EQUAL_INT(
			 "has_failed",
			 has_failed,
			 0 );

			SCCA_TEST_ASSERT_GREATER_THAN_INT(
			 "number_of_failures",
			 number_of_failures,
			 0 );
		}
		memory_free(
		 file_data );

		file_data = NULL;
	}
	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	scca_test_file_io_failing_operation    = SCCA_TEST_FILE_IO_OPERATION_NONE;
	scca_test_file_io_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libscca_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

/* Tests closing a file with a file IO handle or internal values that fail
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_close_errors(
     void )
{
	libbfio_handle_t *file_io_handle       = NULL;
	libcdata_array_t *array                = NULL;
	libcerror_error_t *error               = NULL;
	libscca_file_t *file                   = NULL;
	libscca_filename_strings_t *strings    = NULL;
	libscca_internal_file_t *internal_file = NULL;
	libscca_io_handle_t *io_handle         = NULL;
	uint8_t *file_data                     = NULL;
	size_t file_data_size                  = 0;
	int result                             = 0;
	int test_number                        = 0;

	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V17,
	             0,
	             &file_data_size,
	             &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	for( test_number = 0;
	     test_number < 7;
	     test_number++ )
	{
		result = libscca_file_initialize(
		          &file,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		internal_file = (libscca_internal_file_t *) file;

		result = scca_test_initialize_failing_file_io_handle(
		          &file_io_handle,
		          file_data,
		          file_data_size,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libscca_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBSCCA_OPEN_READ,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_number <= 1 )
		{
			/* Fail to close the file IO handle that was opened by the library
			 */
			scca_test_file_io_failing_operation    = SCCA_TEST_FILE_IO_OPERATION_CLOSE;
			scca_test_file_io_attempts_before_fail = 0;
		}
		else if( test_number == 2 )
		{
			/* Fail to free the file IO handle as if it was created by the library,
			 * which also frees the file IO handle
			 */
			internal_file->file_io_handle_created_in_library = 1;

			file_io_handle = NULL;

			scca_test_file_io_failing_operation    = SCCA_TEST_FILE_IO_OPERATION_FREE;
			scca_test_file_io_attempts_before_fail = 0;
		}
		else if( test_number == 3 )
		{
			array                             = internal_file->file_metrics_array;
			internal_file->file_metrics_array = NULL;
		}
		else if( test_number == 4 )
		{
			strings                         = internal_file->filename_strings;
			internal_file->filename_strings = NULL;
		}
		else if( test_number == 5 )
		{
			array                        = internal_file->volumes_array;
			internal_file->volumes_array = NULL;
		}
		else if( test_number == 6 )
		{
			io_handle                = internal_file->io_handle;
			internal_file->io_handle = NULL;
		}
		if( test_number == 1 )
		{
			/* libscca_file_free closes the file and propagates the failure
			 */
			result = libscca_file_free(
			          &file,
			          &error );
		}
		else
		{
			result = libscca_file_close(
			          file,
			          &error );
		}
		scca_test_file_io_failing_operation    = SCCA_TEST_FILE_IO_OPERATION_NONE;
		scca_test_file_io_attempts_before_fail = -1;

		/* Restore the values that were removed so they are freed
		 */
		if( test_number == 3 )
		{
			internal_file->file_metrics_array = array;
		}
		else if( test_number == 4 )
		{
			internal_file->filename_strings = strings;
		}
		else if( test_number == 5 )
		{
			internal_file->volumes_array = array;
		}
		else if( test_number == 6 )
		{
			internal_file->io_handle = io_handle;
		}
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		if( test_number != 1 )
		{
			result = libscca_file_free(
			          &file,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		SCCA_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		if( file_io_handle != NULL )
		{
			result = libbfio_handle_free(
			          &file_io_handle,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	memory_free(
	 file_data );

	return( 1 );

on_error:
	scca_test_file_io_failing_operation    = SCCA_TEST_FILE_IO_OPERATION_NONE;
	scca_test_file_io_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libscca_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

/* Tests the functions of a file with missing or already set internal values
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_internal_value_errors(
     void )
{
	libcerror_error_t *error               = NULL;
	libscca_file_t *file                   = NULL;
	libscca_internal_file_t *internal_file = NULL;
	libscca_io_handle_t *io_handle         = NULL;
	uint64_t value_64bit                   = 1;
	uint32_t value_32bit                   = 1;
	int result                             = 0;
	int test_number                        = 0;

	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file = (libscca_internal_file_t *) file;

	/* Without file information
	 */
	result = libscca_file_get_last_run_time(
	          file,
	          0,
	          &value_64bit,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_run_count(
	          file,
	          &value_32bit,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* With values already set, the pointers are not dereferenced
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		internal_file->compressed_blocks_list  = ( test_number == 0 ) ? (libfdata_list_t *) &value_32bit : NULL;
		internal_file->compressed_blocks_cache = ( test_number == 1 ) ? (libfcache_cache_t *) &value_32bit : NULL;
		internal_file->file_header             = ( test_number == 2 ) ? (libscca_file_header_t *) &value_32bit : NULL;
		internal_file->file_information        = ( test_number == 3 ) ? (libscca_file_information_t *) &value_32bit : NULL;

		result = libscca_file_open_read(
		          internal_file,
		          NULL,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		/* Opening for reading also fails on the missing file IO handle
		 */
		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_RUNTIME,
		          LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libcerror_error_free(
		 &error );
	}
	internal_file->file_information = NULL;

	/* Without IO handle
	 */
	io_handle                = internal_file->io_handle;
	internal_file->io_handle = NULL;

	result = libscca_file_signal_abort(
	          file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libscca_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_format_version(
	          file,
	          &value_32bit,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* The file information is not dereferenced
	 */
	internal_file->file_information = (libscca_file_information_t *) &value_32bit;

	result = libscca_file_get_last_run_time(
	          file,
	          0,
	          &value_64bit,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_RUNTIME,
	          LIBCERROR_RUNTIME_ERROR_VALUE_MISSING );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	internal_file->file_information = NULL;
	internal_file->io_handle        = io_handle;
	io_handle                       = NULL;

	SCCA_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 1 );

	SCCA_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 1 );

	/* Opening a file for reading resets an earlier abort
	 */
	result = libscca_file_signal_abort(
	          file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libscca_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 internal_file->io_handle->abort,
	 0 );

	/* Without file IO handle
	 */
	result = libscca_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBSCCA_OPEN_READ,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	/* Without access flags
	 */
	result = libscca_file_open(
	          file,
	          "test.pf",
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		/* Restore the values that were replaced so they are freed
		 */
		internal_file = (libscca_internal_file_t *) file;

		internal_file->compressed_blocks_list  = NULL;
		internal_file->compressed_blocks_cache = NULL;
		internal_file->file_header             = NULL;
		internal_file->file_information        = NULL;

		if( io_handle != NULL )
		{
			internal_file->io_handle = io_handle;
		}
		libscca_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Fails to free a value
 * Callback for the compressed blocks list, cache and data stream
 * Returns -1
 */
int scca_test_file_free_value_with_error(
     intptr_t **value,
     libcerror_error_t **error )
{
	*value = NULL;

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
	 "scca_test_file_free_value_with_error: unable to free value." );

	return( -1 );
}

/* Tests the libscca_file_close and libscca_file_free functions with values that cannot be freed
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_free_errors(
     void )
{
	libbfio_handle_t *file_io_handle                          = NULL;
	libcerror_error_t *error                                  = NULL;
	libscca_file_t *file                                      = NULL;
	libscca_internal_file_t *internal_file                    = NULL;
	libscca_internal_volume_information_t *volume_information = NULL;
	uint8_t *file_data                                        = NULL;
	size_t file_data_size                                     = 0;
	int dummy_value                                           = 0;
	int entry_index                                           = 0;
	int result                                                = 0;
	int test_number                                           = 0;

	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V30_1,
	             1,
	             &file_data_size,
	             &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		result = libscca_file_initialize(
		          &file,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		internal_file = (libscca_internal_file_t *) file;

		result = scca_test_open_file_io_handle(
		          &file_io_handle,
		          file_data,
		          file_data_size,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libscca_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBSCCA_OPEN_READ,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Replace the compressed blocks list, cache or data stream with one
		 * that has a value that cannot be freed
		 */
		if( test_number == 0 )
		{
			result = libfdata_list_free(
			          &( internal_file->compressed_blocks_list ),
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libfdata_list_initialize(
			          &( internal_file->compressed_blocks_list ),
			          (intptr_t *) &dummy_value,
			          &scca_test_file_free_value_with_error,
			          NULL,
			          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libscca_compressed_block_read_element_data,
			          NULL,
			          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else if( test_number == 1 )
		{
			result = libfcache_cache_set_value_by_index(
			          internal_file->compressed_blocks_cache,
			          0,
			          0,
			          0,
			          0,
			          (intptr_t *) &dummy_value,
			          &scca_test_file_free_value_with_error,
			          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else
		{
			result = libfdata_stream_free(
			          &( internal_file->uncompressed_data_stream ),
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libfdata_stream_initialize(
			          &( internal_file->uncompressed_data_stream ),
			          (intptr_t *) &dummy_value,
			          &scca_test_file_free_value_with_error,
			          NULL,
			          NULL,
			          &libscca_io_handle_read_segment_data,
			          NULL,
			          &libscca_io_handle_seek_segment_offset,
			          LIBFDATA_DATA_HANDLE_FLAG_MANAGED,
			          &error );

			SCCA_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			SCCA_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		result = libscca_file_close(
		          file,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libscca_file_free(
		          &file,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = scca_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	memory_free(
	 file_data );

	file_data = NULL;

	/* A volume information with directory strings that cannot be freed, since
	 * the value only consists of 0-byte values
	 */
	result = libscca_file_initialize(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_file = (libscca_internal_file_t *) file;

	result = libscca_volume_information_initialize(
	          (libscca_volume_information_t **) &volume_information,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	volume_information->directory_strings = (libfvalue_value_t *) memory_allocate(
	                                                               512 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "volume_information->directory_strings",
	 volume_information->directory_strings );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memory_set(
	  volume_information->directory_strings,
	  0,
	  512 ) );

	result = libcdata_array_append_entry(
	          internal_file->volumes_array,
	          &entry_index,
	          (intptr_t *) volume_information,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The volume information is now freed with the file
	 */
	volume_information = NULL;

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume_information != NULL )
	{
		libscca_internal_volume_information_free(
		 &volume_information,
		 NULL );
	}
	if( file != NULL )
	{
		libscca_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

#if defined( HAVE_SCCA_TEST_MEMORY )

/* Tests the libscca_file_initialize, libscca_file_open_file_io_handle and
 * libscca_file_open functions with memory functions failing
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_open_with_memory_errors(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	/* The result of memcpy and memset is only checked when optimization is disabled
	 */
	int *attempts_before_fail[ 4 ]   = {
		&scca_test_malloc_attempts_before_fail,
		&scca_test_realloc_attempts_before_fail,
		&scca_test_memcpy_attempts_before_fail,
		&scca_test_memset_attempts_before_fail };

#if defined( OPTIMIZATION_DISABLED )
	int number_of_functions          = 4;
#else
	int number_of_functions          = 2;
#endif
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libscca_file_t *file             = NULL;
	uint8_t *file_data               = NULL;
	size_t file_data_size            = 0;
	int attempt                      = 0;
	int compressed                   = 0;
	int function_index               = 0;
	int has_failed                   = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = scca_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Fail every allocation of libscca_file_initialize in turn
	 */
	for( attempt = 0;
	     attempt < 64;
	     attempt++ )
	{
		scca_test_malloc_attempts_before_fail = attempt;

		result = libscca_file_initialize(
		          &file,
		          &error );

		has_failed = ( scca_test_malloc_attempts_before_fail == -1 );

		scca_test_malloc_attempts_before_fail = -1;

		if( has_failed == 0 )
		{
			break;
		}
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( compressed = 0;
	     compressed <= 1;
	     compressed++ )
	{
		file_data = scca_test_data_generate_prefetch_file(
		             SCCA_TEST_PREFETCH_VARIANT_V30_1,
		             compressed,
		             &file_data_size,
		             &error );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "file_data",
		 file_data );

		for( function_index = 0;
		     function_index < number_of_functions;
		     function_index++ )
		{
			for( attempt = 0;
			     attempt < 512;
			     attempt++ )
			{
				result = scca_test_open_file_io_handle(
				          &file_io_handle,
				          file_data,
				          file_data_size,
				          &error );

				SCCA_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*( attempts_before_fail[ function_index ] ) = attempt;

				result = libscca_file_open_file_io_handle(
				          file,
				          file_io_handle,
				          LIBSCCA_OPEN_READ,
				          &error );

				has_failed = ( *( attempts_before_fail[ function_index ] ) == -1 );

				*( attempts_before_fail[ function_index ] ) = -1;

				if( has_failed != 0 )
				{
					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 -1 );

					SCCA_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				else
				{
					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					result = libscca_file_close(
					          file,
					          &error );

					SCCA_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				result = scca_test_close_file_io_handle(
				          &file_io_handle,
				          &error );

				SCCA_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				if( has_failed == 0 )
				{
					break;
				}
			}
			SCCA_TEST_ASSERT_EQUAL_INT(
			 "has_failed",
			 has_failed,
			 0 );
		}
		memory_free(
		 file_data );

		file_data = NULL;
	}
	/* Fail every allocation of libscca_file_open in turn
	 */
	for( attempt = 0;
	     attempt < 512;
	     attempt++ )
	{
		scca_test_malloc_attempts_before_fail = attempt;

		result = libscca_file_open(
		          file,
		          narrow_source,
		          LIBSCCA_OPEN_READ,
		          &error );

		has_failed = ( scca_test_malloc_attempts_before_fail == -1 );

		scca_test_malloc_attempts_before_fail = -1;

		if( has_failed == 0 )
		{
			break;
		}
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	SCCA_TEST_ASSERT_EQUAL_INT(
	 "has_failed",
	 has_failed,
	 0 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libscca_file_close(
	          file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libscca_file_free(
	          &file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	scca_test_malloc_attempts_before_fail  = -1;
	scca_test_realloc_attempts_before_fail = -1;
	scca_test_memcpy_attempts_before_fail  = -1;
	scca_test_memset_attempts_before_fail  = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libscca_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

/* Tests the libscca_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_signal_abort(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_signal_abort(
	          file,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_signal_abort(
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_format_version function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_format_version(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t format_version  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_format_version(
	          file,
	          &format_version,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_format_version(
	          NULL,
	          &format_version,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_format_version(
	          file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_utf8_executable_filename_size function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_utf8_executable_filename_size(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	size_t utf8_string_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_utf8_executable_filename_size(
	          file,
	          &utf8_string_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_utf8_executable_filename_size(
	          NULL,
	          &utf8_string_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_executable_filename_size(
	          file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_utf8_executable_filename function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_utf8_executable_filename(
     libscca_file_t *file )
{
	uint8_t utf8_string[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_utf8_executable_filename(
	          file,
	          utf8_string,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_utf8_executable_filename(
	          NULL,
	          utf8_string,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_executable_filename(
	          file,
	          NULL,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_executable_filename(
	          file,
	          utf8_string,
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_executable_filename(
	          file,
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_utf16_executable_filename_size function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_utf16_executable_filename_size(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_utf16_executable_filename_size(
	          file,
	          &utf16_string_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_utf16_executable_filename_size(
	          NULL,
	          &utf16_string_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_executable_filename_size(
	          file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_utf16_executable_filename function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_utf16_executable_filename(
     libscca_file_t *file )
{
	uint16_t utf16_string[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_utf16_executable_filename(
	          file,
	          utf16_string,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_utf16_executable_filename(
	          NULL,
	          utf16_string,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_executable_filename(
	          file,
	          NULL,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_executable_filename(
	          file,
	          utf16_string,
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_executable_filename(
	          file,
	          utf16_string,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_prefetch_hash function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_prefetch_hash(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t prefetch_hash   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_prefetch_hash(
	          file,
	          &prefetch_hash,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_prefetch_hash(
	          NULL,
	          &prefetch_hash,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_prefetch_hash(
	          file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_last_run_time function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_last_run_time(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint64_t filetime        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_last_run_time(
	          file,
	          0,
	          &filetime,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_last_run_time(
	          NULL,
	          0,
	          &filetime,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_last_run_time(
	          file,
	          -1,
	          &filetime,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_last_run_time(
	          file,
	          0,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_run_count function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_run_count(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t run_count       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_run_count(
	          file,
	          &run_count,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_run_count(
	          NULL,
	          &run_count,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_run_count(
	          file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_number_of_file_metrics_entries function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_number_of_file_metrics_entries(
     libscca_file_t *file )
{
	libcerror_error_t *error           = NULL;
	int number_of_file_metrics_entries = 0;
	int result                         = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_number_of_file_metrics_entries(
	          file,
	          &number_of_file_metrics_entries,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_number_of_file_metrics_entries(
	          NULL,
	          &number_of_file_metrics_entries,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_number_of_file_metrics_entries(
	          file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_file_metrics_entry function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_file_metrics_entry(
     libscca_file_t *file )
{
	libcerror_error_t *error             = NULL;
	libscca_file_metrics_t *file_metrics = NULL;
	int result                           = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_file_metrics_entry(
	          file,
	          0,
	          &file_metrics,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_metrics",
	 file_metrics );

	result = libscca_file_metrics_free(
	          &file_metrics,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_file_metrics_entry(
	          NULL,
	          0,
	          &file_metrics,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file_metrics",
	 file_metrics );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_file_metrics_entry(
	          file,
	          -1,
	          &file_metrics,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file_metrics",
	 file_metrics );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_file_metrics_entry(
	          file,
	          0,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "file_metrics",
	 file_metrics );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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
	if( file_metrics != NULL )
	{
		libscca_file_metrics_free(
		 &file_metrics,
		 NULL );
	}
	return( 0 );
}

/* Tests the libscca_file_get_number_of_filenames function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_number_of_filenames(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	int number_of_filenames  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_number_of_filenames(
	          file,
	          &number_of_filenames,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_number_of_filenames(
	          NULL,
	          &number_of_filenames,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_number_of_filenames(
	          file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_utf8_filename_size function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_utf8_filename_size(
     libscca_file_t *file )
{
	libcerror_error_t *error  = NULL;
	size_t utf8_filename_size = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_utf8_filename_size(
	          file,
	          0,
	          &utf8_filename_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_utf8_filename_size(
	          NULL,
	          0,
	          &utf8_filename_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_filename_size(
	          file,
	          -1,
	          &utf8_filename_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_filename_size(
	          file,
	          0,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_utf8_filename function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_utf8_filename(
     libscca_file_t *file )
{
	uint8_t utf8_filename[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_utf8_filename(
	          file,
	          0,
	          utf8_filename,
	          512,
	          &error );

	SCCA_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_utf8_filename(
	          NULL,
	          0,
	          utf8_filename,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_filename(
	          file,
	          -1,
	          utf8_filename,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_filename(
	          file,
	          0,
	          NULL,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_filename(
	          file,
	          0,
	          utf8_filename,
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf8_filename(
	          file,
	          0,
	          utf8_filename,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_utf16_filename_size function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_utf16_filename_size(
     libscca_file_t *file )
{
	libcerror_error_t *error   = NULL;
	size_t utf16_filename_size = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_utf16_filename_size(
	          file,
	          0,
	          &utf16_filename_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_utf16_filename_size(
	          NULL,
	          0,
	          &utf16_filename_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_filename_size(
	          file,
	          -1,
	          &utf16_filename_size,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_filename_size(
	          file,
	          0,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_utf16_filename function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_utf16_filename(
     libscca_file_t *file )
{
	uint16_t utf16_filename[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_utf16_filename(
	          file,
	          0,
	          utf16_filename,
	          512,
	          &error );

	SCCA_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_utf16_filename(
	          NULL,
	          0,
	          utf16_filename,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_filename(
	          file,
	          -1,
	          utf16_filename,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_filename(
	          file,
	          0,
	          NULL,
	          512,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_filename(
	          file,
	          0,
	          utf16_filename,
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_utf16_filename(
	          file,
	          0,
	          utf16_filename,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_number_of_volumes function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_number_of_volumes(
     libscca_file_t *file )
{
	libcerror_error_t *error = NULL;
	int number_of_volumes    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_number_of_volumes(
	          file,
	          &number_of_volumes,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_number_of_volumes(
	          NULL,
	          &number_of_volumes,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_number_of_volumes(
	          file,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libscca_file_get_volume_information function
 * Returns 1 if successful or 0 if not
 */
int scca_test_file_get_volume_information(
     libscca_file_t *file )
{
	libcerror_error_t *error                         = NULL;
	libscca_volume_information_t *volume_information = NULL;
	int result                                       = 0;

	/* Test regular cases
	 */
	result = libscca_file_get_volume_information(
	          file,
	          0,
	          &volume_information,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "volume_information",
	 volume_information );

	result = libscca_volume_information_free(
	          &volume_information,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libscca_file_get_volume_information(
	          NULL,
	          0,
	          &volume_information,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_volume_information(
	          file,
	          -1,
	          &volume_information,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libscca_file_get_volume_information(
	          file,
	          0,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "volume_information",
	 volume_information );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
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
	if( volume_information != NULL )
	{
		libscca_volume_information_free(
		 &volume_information,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	FILE *temp_file                  = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libscca_file_t *file             = NULL;
	system_character_t *source       = NULL;
	uint8_t *synthetic_data          = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	size_t synthetic_data_size       = 0;
	size_t write_count               = 0;
	int has_temp_file                = 0;
	int result                       = 0;

	while( ( option = scca_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( source == NULL )
	{
		synthetic_data = scca_test_data_generate_prefetch_file(
		                  SCCA_TEST_PREFETCH_VARIANT_V26,
		                  0,
		                  &synthetic_data_size,
		                  &error );

		if( synthetic_data != NULL )
		{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
			temp_file = file_stream_open_wide(
			             _SYSTEM_STRING( "tmp_scca_test_file.pf" ),
			             _SYSTEM_STRING( "wb" ) );
#else
			temp_file = file_stream_open(
			             "tmp_scca_test_file.pf",
			             FILE_STREAM_BINARY_OPEN_WRITE );
#endif
			if( temp_file != NULL )
			{
				write_count = file_stream_write(
				               temp_file,
				               synthetic_data,
				               synthetic_data_size );

				file_stream_close(
				 temp_file );

				if( write_count == synthetic_data_size )
				{
					source        = _SYSTEM_STRING( "tmp_scca_test_file.pf" );
					has_temp_file = 1;
				}
				else
				{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
					_wremove(
					 _SYSTEM_STRING( "tmp_scca_test_file.pf" ) );
#else
					remove(
					 "tmp_scca_test_file.pf" );
#endif
				}
			}
			memory_free(
			 synthetic_data );

			synthetic_data = NULL;
		}
		else if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( SCCA_TEST_FILE_VERBOSE )
	libscca_notify_set_verbose(
	 1 );
	libscca_notify_set_stream(
	 stderr,
	 NULL );
#endif

	SCCA_TEST_RUN(
	 "libscca_file_initialize",
	 scca_test_file_initialize );

	SCCA_TEST_RUN(
	 "libscca_file_free",
	 scca_test_file_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        SCCA_TEST_ASSERT_IS_NOT_NULL(
	         "file_io_handle",
	         file_io_handle );

	        SCCA_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        SCCA_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libscca_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		SCCA_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_open",
		 scca_test_file_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_open_wide",
		 scca_test_file_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_open_file_io_handle",
		 scca_test_file_open_file_io_handle,
		 source );

		SCCA_TEST_RUN(
		 "libscca_file_close",
		 scca_test_file_close );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_open_close",
		 scca_test_file_open_close,
		 source );

		/* Initialize file for tests
		 */
		result = scca_test_file_open_source(
		          &file,
		          file_io_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_signal_abort",
		 scca_test_file_signal_abort,
		 file );

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

		SCCA_TEST_RUN(
		 "libscca_file_open_read",
		 scca_test_file_open_read );

		SCCA_TEST_RUN(
		 "libscca_file_open_read",
		 scca_test_file_open_read_patched_data );

		SCCA_TEST_RUN(
		 "libscca_file_open_file_io_handle",
		 scca_test_file_open_file_io_handle_with_io_errors );

		SCCA_TEST_RUN(
		 "libscca_file_close",
		 scca_test_file_close_errors );

		SCCA_TEST_RUN(
		 "libscca_file_free",
		 scca_test_file_free_errors );

		SCCA_TEST_RUN(
		 "libscca_file_open_read",
		 scca_test_file_internal_value_errors );

#if defined( HAVE_SCCA_TEST_MEMORY )

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_open_file_io_handle",
		 scca_test_file_open_with_memory_errors,
		 source );

#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_format_version",
		 scca_test_file_get_format_version,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_utf8_executable_filename_size",
		 scca_test_file_get_utf8_executable_filename_size,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_utf8_executable_filename",
		 scca_test_file_get_utf8_executable_filename,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_utf16_executable_filename_size",
		 scca_test_file_get_utf16_executable_filename_size,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_utf16_executable_filename",
		 scca_test_file_get_utf16_executable_filename,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_prefetch_hash",
		 scca_test_file_get_prefetch_hash,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_last_run_time",
		 scca_test_file_get_last_run_time,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_run_count",
		 scca_test_file_get_run_count,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_number_of_file_metrics_entries",
		 scca_test_file_get_number_of_file_metrics_entries,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_file_metrics_entry",
		 scca_test_file_get_file_metrics_entry,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_number_of_filenames",
		 scca_test_file_get_number_of_filenames,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_utf8_filename_size",
		 scca_test_file_get_utf8_filename_size,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_utf8_filename",
		 scca_test_file_get_utf8_filename,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_utf16_filename_size",
		 scca_test_file_get_utf16_filename_size,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_utf16_filename",
		 scca_test_file_get_utf16_filename,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_number_of_volumes",
		 scca_test_file_get_number_of_volumes,
		 file );

		SCCA_TEST_RUN_WITH_ARGS(
		 "libscca_file_get_volume_information",
		 scca_test_file_get_volume_information,
		 file );

		/* Clean up
		 */
		result = scca_test_file_close_source(
		          &file,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        SCCA_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	if( has_temp_file != 0 )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		_wremove(
		 _SYSTEM_STRING( "tmp_scca_test_file.pf" ) );
#else
		remove(
		 "tmp_scca_test_file.pf" );
#endif
	}
	return( EXIT_SUCCESS );

on_error:
	if( has_temp_file != 0 )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		_wremove(
		 _SYSTEM_STRING( "tmp_scca_test_file.pf" ) );
#else
		remove(
		 "tmp_scca_test_file.pf" );
#endif
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libscca_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}


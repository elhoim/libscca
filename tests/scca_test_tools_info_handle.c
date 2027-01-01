/*
 * Tools info_handle type test program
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

#include "scca_test_data.h"
#include "scca_test_function_hooks.h"
#include "scca_test_libcerror.h"
#include "scca_test_macros.h"
#include "scca_test_memory.h"
#include "scca_test_unused.h"

#include "../sccatools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )
#include "../libscca/libscca_file.h"
#include "../libscca/libscca_filename_string.h"
#endif

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_SCCA_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		scca_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( scca_test_malloc_attempts_before_fail != -1 )
		{
			scca_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		scca_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( scca_test_memset_attempts_before_fail != -1 )
		{
			scca_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = info_handle_signal_abort(
	          info_handle,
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
	result = info_handle_signal_abort(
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_set_ascii_codepage(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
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

	result = info_handle_set_ascii_codepage(
	          info_handle,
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_filetime_value_fprint and
 * info_handle_name_value_fprint functions
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_fprint_values(
     void )
{
	FILE *stream               = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	info_handle->notify_stream = stream;

	/* Test info_handle_filetime_value_fprint regular and error cases
	 */
	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "Creation time",
	          0,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "Creation time",
	          (uint64_t) 0x01d0000000000000ULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_filetime_value_fprint(
	          NULL,
	          "Creation time",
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

#if defined( HAVE_SCCA_TEST_MEMORY )
	scca_test_malloc_attempts_before_fail = 0;

	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "Creation time",
	          (uint64_t) 0x01d0000000000000ULL,
	          &error );

	if( scca_test_malloc_attempts_before_fail != -1 )
	{
		scca_test_malloc_attempts_before_fail = -1;
	}
	else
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
#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

	/* Test info_handle_name_value_fprint regular and error cases
	 */
	result = info_handle_name_value_fprint(
	          info_handle,
	          _SYSTEM_STRING( "TEST.EXE" ),
	          8,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_name_value_fprint(
	          NULL,
	          _SYSTEM_STRING( "TEST.EXE" ),
	          8,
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

	result = info_handle_name_value_fprint(
	          info_handle,
	          NULL,
	          8,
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
	fclose(
	 stream );

	stream = NULL;

	result = info_handle_free(
	          &info_handle,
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
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input, info_handle_file_fprint, and
 * info_handle_close_input functions
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_file_fprint(
     void )
{
	int variants[ 2 ]          = {
		SCCA_TEST_PREFETCH_VARIANT_V17,
		SCCA_TEST_PREFETCH_VARIANT_V26 };

	FILE *output_stream        = NULL;
	FILE *temp_file            = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	uint8_t *file_data         = NULL;
	size_t file_data_size      = 0;
	size_t write_count         = 0;
	int has_temp_file          = 0;
	int result                 = 0;
	int variant_index          = 0;

#if defined( HAVE_SCCA_TEST_MEMORY )
	int test_number            = 0;
#endif

	/* Test error cases with NULL info_handle
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "tmp_scca_test_info_handle.pf" ),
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

	result = info_handle_close_input(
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

	result = info_handle_file_fprint(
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

	/* Test regular cases with v17 (1 last run time) and v26 (8 last run times)
	 */
	output_stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	for( variant_index = 0;
	     variant_index < 2;
	     variant_index++ )
	{
		file_data = scca_test_data_generate_prefetch_file(
		             variants[ variant_index ],
		             0,
		             &file_data_size,
		             &error );

		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "file_data",
		 file_data );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		temp_file = file_stream_open_wide(
		             _SYSTEM_STRING( "tmp_scca_test_info_handle.pf" ),
		             _SYSTEM_STRING( "wb" ) );
#else
		temp_file = file_stream_open(
		             "tmp_scca_test_info_handle.pf",
		             FILE_STREAM_BINARY_OPEN_WRITE );
#endif
		SCCA_TEST_ASSERT_IS_NOT_NULL(
		 "temp_file",
		 temp_file );

		has_temp_file = 1;

		write_count = file_stream_write(
		               temp_file,
		               file_data,
		               file_data_size );

		file_stream_close(
		 temp_file );

		temp_file = NULL;

		SCCA_TEST_ASSERT_EQUAL_SIZE(
		 "write_count",
		 write_count,
		 file_data_size );

		memory_free(
		 file_data );

		file_data = NULL;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		info_handle->notify_stream = output_stream;

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "tmp_scca_test_info_handle.pf" ),
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( HAVE_SCCA_TEST_MEMORY )
		if( variant_index == 0 )
		{
			for( test_number = 0;
			     test_number < 12;
			     test_number++ )
			{
				scca_test_malloc_attempts_before_fail = test_number;

				result = info_handle_file_fprint(
				          info_handle,
				          &error );

				if( scca_test_malloc_attempts_before_fail != -1 )
				{
					scca_test_malloc_attempts_before_fail = -1;
				}
				else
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
			}
		}
#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

		result = info_handle_close_input(
		          info_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test info_handle_file_fprint on closed info_handle
		 */
		result = info_handle_file_fprint(
		          info_handle,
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

		/* Test error cases on closed info_handle
		 */
		result = info_handle_close_input(
		          info_handle,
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

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "nonexistent_scca_test_file.pf" ),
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

		result = info_handle_free(
		          &info_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	fclose(
	 output_stream );

	output_stream = NULL;

	if( has_temp_file != 0 )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		_wremove(
		 _SYSTEM_STRING( "tmp_scca_test_info_handle.pf" ) );
#else
		remove(
		 "tmp_scca_test_info_handle.pf" );
#endif
	}
	return( 1 );

on_error:
	if( has_temp_file != 0 )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		_wremove(
		 _SYSTEM_STRING( "tmp_scca_test_info_handle.pf" ) );
#else
		remove(
		 "tmp_scca_test_info_handle.pf" );
#endif
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( temp_file != NULL )
	{
		file_stream_close(
		 temp_file );
	}
	if( output_stream != NULL )
	{
		fclose(
		 output_stream );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Creates an info handle with a version 26 file open that was read from data
 * The file must be removed after the info handle is freed
 * Returns 1 if successful or -1 on error
 */
int scca_test_tools_info_handle_open_data(
     info_handle_t **info_handle,
     FILE *output_stream,
     libcerror_error_t **error )
{
	FILE *temp_file       = NULL;
	uint8_t *file_data    = NULL;
	size_t file_data_size = 0;
	size_t write_count    = 0;
	int result            = -1;

	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V26,
	             0,
	             &file_data_size,
	             error );

	if( file_data == NULL )
	{
		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	temp_file = file_stream_open_wide(
	             _SYSTEM_STRING( "tmp_scca_test_info_handle.pf" ),
	             _SYSTEM_STRING( "wb" ) );
#else
	temp_file = file_stream_open(
	             "tmp_scca_test_info_handle.pf",
	             FILE_STREAM_BINARY_OPEN_WRITE );
#endif
	if( temp_file != NULL )
	{
		write_count = file_stream_write(
		               temp_file,
		               file_data,
		               file_data_size );

		file_stream_close(
		 temp_file );
	}
	memory_free(
	 file_data );

	if( ( write_count == file_data_size )
	 && ( info_handle_initialize(
	       info_handle,
	       error ) == 1 ) )
	{
		( *info_handle )->notify_stream = output_stream;

		result = info_handle_open_input(
		          *info_handle,
		          _SYSTEM_STRING( "tmp_scca_test_info_handle.pf" ),
		          error );
	}
	return( result );
}

/* Removes the file created by scca_test_tools_info_handle_open_data
 */
void scca_test_tools_info_handle_remove_data(
      void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 _SYSTEM_STRING( "tmp_scca_test_info_handle.pf" ) );
#else
	remove(
	 "tmp_scca_test_info_handle.pf" );
#endif
}

/* Tests the info_handle functions without an input file and with malloc failing
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_errors(
     void )
{
	FILE *output_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	libscca_file_t *input_file = NULL;
	int result                 = 0;

#if defined( HAVE_SCCA_TEST_MEMORY )
	int attempt                = 0;
	int has_failed             = 0;
#endif

	output_stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = scca_test_tools_info_handle_open_data(
	          &info_handle,
	          output_stream,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	input_file              = info_handle->input_file;
	info_handle->input_file = NULL;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	info_handle->input_file = input_file;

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

	/* Print once so the output stream has allocated its buffer
	 */
	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Fail every allocation of info_handle_file_fprint in turn
	 */
	for( attempt = 0;
	     attempt < 256;
	     attempt++ )
	{
		scca_test_malloc_attempts_before_fail = attempt;

		result = info_handle_file_fprint(
		          info_handle,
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
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

	result = info_handle_free(
	          &info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 output_stream );

	scca_test_tools_info_handle_remove_data();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( output_stream != NULL )
	{
		fclose(
		 output_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	scca_test_tools_info_handle_remove_data();

	return( 0 );
}

#if defined( SCCA_TEST_FUNCTION_HOOKS ) || defined( HAVE_SCCA_TEST_MEMORY )

/* Tests the info_handle functions with snprintf and memset failing
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_function_errors(
     void )
{
	FILE *output_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	output_stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = scca_test_tools_info_handle_open_data(
	          &info_handle,
	          output_stream,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( SCCA_TEST_FUNCTION_HOOKS )

	/* Fail to format the name of the first last run time
	 */
	scca_test_snprintf_attempts_before_fail = 0;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	if( scca_test_snprintf_attempts_before_fail != -1 )
	{
		scca_test_snprintf_attempts_before_fail = -1;
	}
	else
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
#endif /* defined( SCCA_TEST_FUNCTION_HOOKS ) */

#if defined( HAVE_SCCA_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Fail to close the input file while freeing the info handle,
	 * since the IO handle cannot be cleared
	 */
	scca_test_memset_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
	          &error );

	if( scca_test_memset_attempts_before_fail != -1 )
	{
		scca_test_memset_attempts_before_fail = -1;
	}
	else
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
#endif /* defined( HAVE_SCCA_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	if( info_handle != NULL )
	{
		result = info_handle_free(
		          &info_handle,
		          &error );

		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		SCCA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	fclose(
	 output_stream );

	scca_test_tools_info_handle_remove_data();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		fclose(
		 output_stream );
	}
	scca_test_tools_info_handle_remove_data();

	return( 0 );
}

#endif /* defined( SCCA_TEST_FUNCTION_HOOKS ) || defined( HAVE_SCCA_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

/* Tests the info_handle functions with an input file of which internal values are invalid
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_info_handle_invalid_input_file(
     void )
{
	FILE *output_stream                          = NULL;
	info_handle_t *info_handle                   = NULL;
	libcdata_array_t *volumes_array              = NULL;
	libcerror_error_t *error                     = NULL;
	libscca_file_information_t *file_information = NULL;
	libscca_filename_string_t *filename_string   = NULL;
	libscca_filename_strings_t *filename_strings = NULL;
	libscca_internal_file_t *internal_file       = NULL;
	libscca_io_handle_t *io_handle               = NULL;
	size_t data_size                             = 0;
	int entry_index                              = 0;
	int result                                   = 0;

	output_stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = scca_test_tools_info_handle_open_data(
	          &info_handle,
	          output_stream,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_file = (libscca_internal_file_t *) info_handle->input_file;

	/* Without an IO handle the input file cannot be signalled to abort
	 */
	io_handle                = internal_file->io_handle;
	internal_file->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	internal_file->io_handle = io_handle;

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Without file information there is no run count
	 */
	file_information                = internal_file->file_information;
	internal_file->file_information = NULL;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	internal_file->file_information = file_information;

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Without filename strings there is no number of filenames
	 */
	filename_strings                = internal_file->filename_strings;
	internal_file->filename_strings = NULL;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	internal_file->filename_strings = filename_strings;

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* With a filename string of an odd size
	 */
	result = libcdata_array_get_entry_by_index(
	          filename_strings->strings_array,
	          0,
	          (intptr_t **) &filename_string,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_size                  = filename_string->data_size;
	filename_string->data_size = 1;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	filename_string->data_size = data_size;

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Without a volumes array there is no number of volumes
	 */
	volumes_array                = internal_file->volumes_array;
	internal_file->volumes_array = NULL;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	internal_file->volumes_array = volumes_array;

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* With a missing volume information
	 */
	result = libcdata_array_append_entry(
	          volumes_array,
	          &entry_index,
	          NULL,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_file_fprint(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SCCA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fclose(
	 output_stream );

	scca_test_tools_info_handle_remove_data();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		fclose(
		 output_stream );
	}
	scca_test_tools_info_handle_remove_data();

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc SCCA_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] SCCA_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc SCCA_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] SCCA_TEST_ATTRIBUTE_UNUSED )
#endif
{
	SCCA_TEST_UNREFERENCED_PARAMETER( argc )
	SCCA_TEST_UNREFERENCED_PARAMETER( argv )

	SCCA_TEST_RUN(
	 "info_handle_initialize",
	 scca_test_tools_info_handle_initialize );

	SCCA_TEST_RUN(
	 "info_handle_free",
	 scca_test_tools_info_handle_free );

	SCCA_TEST_RUN(
	 "info_handle_signal_abort",
	 scca_test_tools_info_handle_signal_abort );

	SCCA_TEST_RUN(
	 "info_handle_set_ascii_codepage",
	 scca_test_tools_info_handle_set_ascii_codepage );

	SCCA_TEST_RUN(
	 "info_handle_fprint_values",
	 scca_test_tools_info_handle_fprint_values );

	SCCA_TEST_RUN(
	 "info_handle_file_fprint",
	 scca_test_tools_info_handle_file_fprint );

	SCCA_TEST_RUN(
	 "info_handle_file_fprint",
	 scca_test_tools_info_handle_errors );

#if defined( SCCA_TEST_FUNCTION_HOOKS ) || defined( HAVE_SCCA_TEST_MEMORY )

	SCCA_TEST_RUN(
	 "info_handle_file_fprint",
	 scca_test_tools_info_handle_function_errors );

#endif /* defined( SCCA_TEST_FUNCTION_HOOKS ) || defined( HAVE_SCCA_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

	SCCA_TEST_RUN(
	 "info_handle_file_fprint",
	 scca_test_tools_info_handle_invalid_input_file );

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}


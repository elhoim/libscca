/*
 * Tools sccainfo functions test program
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
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "scca_test_data.h"
#include "scca_test_function_hooks.h"
#include "scca_test_libcerror.h"
#include "scca_test_macros.h"
#include "scca_test_memory.h"
#include "scca_test_unused.h"

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )
#include "../libscca/libscca_file.h"
#endif
#include "../sccatools/info_handle.h"
#include "../sccatools/sccatools_getopt.h"
#include "../sccatools/sccatools_signal.h"

/* This test program compiles sccainfo.c with main renamed to sccainfo_main
 */
#undef main
#undef wmain

extern info_handle_t *sccainfo_info_handle;
extern int sccainfo_abort;

void sccainfo_signal_handler(
      sccatools_signal_t signal );

int sccainfo_main(
     int argc,
     system_character_t * const argv[] );

/* Runs the main function of sccainfo with a single argument
 * Returns the exit status of sccainfo
 */
int scca_test_tools_sccainfo_run_main(
     system_character_t *argument )
{
	system_character_t *argv[ 3 ] = { NULL, NULL, NULL };

	argv[ 0 ] = (system_character_t *) _SYSTEM_STRING( "sccainfo" );
	argv[ 1 ] = argument;

	/* Restart parsing of the command line options
	 */
	optind = 1;

	return( sccainfo_main(
	         2,
	         argv ) );
}

/* Tests the main function of sccainfo with functions that fail
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_sccainfo_main(
     void )
{
	system_character_t *source = (system_character_t *) _SYSTEM_STRING( "tmp_scca_test_sccainfo.pf" );

	FILE *temp_file            = NULL;
	libcerror_error_t *error   = NULL;
	uint8_t *file_data         = NULL;
	size_t file_data_size      = 0;
	size_t write_count         = 0;
	int has_temp_file          = 0;
	int result                 = 0;

#if defined( HAVE_SCCA_TEST_MEMORY )
	int attempt                = 0;
	int has_failed             = 0;
#endif

	file_data = scca_test_data_generate_prefetch_file(
	             SCCA_TEST_PREFETCH_VARIANT_V17,
	             0,
	             &file_data_size,
	             &error );

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	temp_file = file_stream_open_wide(
	             source,
	             _SYSTEM_STRING( "wb" ) );
#else
	temp_file = file_stream_open(
	             source,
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

	SCCA_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 file_data_size );

	memory_free(
	 file_data );

	file_data = NULL;

	/* Test regular cases
	 */
	result = scca_test_tools_sccainfo_run_main(
	          source );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	SCCA_TEST_ASSERT_IS_NULL(
	 "sccainfo_info_handle",
	 sccainfo_info_handle );

#if defined( SCCA_TEST_FUNCTION_HOOKS )

	/* Fail to initialize the output settings
	 */
	scca_test_setvbuf_attempts_before_fail = 0;

	result = scca_test_tools_sccainfo_run_main(
	          source );

	if( scca_test_setvbuf_attempts_before_fail != -1 )
	{
		scca_test_setvbuf_attempts_before_fail = -1;
	}
	else
	{
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );
	}
#endif /* defined( SCCA_TEST_FUNCTION_HOOKS ) */

#if defined( HAVE_SCCA_TEST_MEMORY )

	/* Fail every allocation in turn, which includes those of creating the info handle,
	 * opening the source file and printing the file information
	 */
	for( attempt = 0;
	     attempt < 512;
	     attempt++ )
	{
		scca_test_malloc_attempts_before_fail = attempt;

		result = scca_test_tools_sccainfo_run_main(
		          source );

		has_failed = ( scca_test_malloc_attempts_before_fail == -1 );

		scca_test_malloc_attempts_before_fail = -1;

		SCCA_TEST_ASSERT_IS_NULL(
		 "sccainfo_info_handle",
		 sccainfo_info_handle );

		if( has_failed == 0 )
		{
			break;
		}
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );
	}
	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

#if defined( OPTIMIZATION_DISABLED )

	/* Fail every memset in turn, which includes the one that clears the IO handle
	 * when the input is closed
	 */
	for( attempt = 0;
	     attempt < 512;
	     attempt++ )
	{
		scca_test_memset_attempts_before_fail = attempt;

		result = scca_test_tools_sccainfo_run_main(
		          source );

		has_failed = ( scca_test_memset_attempts_before_fail == -1 );

		scca_test_memset_attempts_before_fail = -1;

		SCCA_TEST_ASSERT_IS_NULL(
		 "sccainfo_info_handle",
		 sccainfo_info_handle );

		if( has_failed == 0 )
		{
			break;
		}
		SCCA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );
	}
	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_SCCA_TEST_MEMORY ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 source );
#else
	remove(
	 source );
#endif
	return( 1 );

on_error:
	if( has_temp_file != 0 )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		_wremove(
		 source );
#else
		remove(
		 source );
#endif
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

#if !defined( WINAPI )

/* Tests the sccainfo_signal_handler function
 * Note that this function closes stdin
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_sccainfo_signal_handler(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )
	libscca_io_handle_t *io_handle = NULL;
#endif

	/* Without an info handle
	 */
	sccainfo_signal_handler(
	 0 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "sccainfo_abort",
	 sccainfo_abort,
	 1 );

	/* With an info handle, stdin was already closed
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

	sccainfo_info_handle = info_handle;

	sccainfo_signal_handler(
	 0 );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "info_handle->abort",
	 info_handle->abort,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT )

	/* With an info handle that cannot be signalled to abort
	 */
	io_handle = ( (libscca_internal_file_t *) info_handle->input_file )->io_handle;

	( (libscca_internal_file_t *) info_handle->input_file )->io_handle = NULL;

	info_handle->abort = 0;

	sccainfo_signal_handler(
	 0 );

	( (libscca_internal_file_t *) info_handle->input_file )->io_handle = io_handle;

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "info_handle->abort",
	 info_handle->abort,
	 1 );

#endif /* defined( __GNUC__ ) && !defined( LIBSCCA_DLL_IMPORT ) */

	sccainfo_info_handle = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	SCCA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	sccainfo_info_handle = NULL;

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

#endif /* !defined( WINAPI ) */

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
	 "main",
	 scca_test_tools_sccainfo_main );

#if !defined( WINAPI )

	SCCA_TEST_RUN(
	 "sccainfo_signal_handler",
	 scca_test_tools_sccainfo_signal_handler );

#endif /* !defined( WINAPI ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

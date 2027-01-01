/*
 * Tools output functions test program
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
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "scca_test_function_hooks.h"
#include "scca_test_libcerror.h"
#include "scca_test_macros.h"
#include "scca_test_unused.h"

#include "../sccatools/sccatools_output.h"

/* Tests the sccatools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = sccatools_output_initialize(
	          _IONBF,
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
	result = sccatools_output_initialize(
	          -1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the sccatools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_output_copyright_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream case
	 */
	sccatools_output_copyright_fprint(
	 NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	sccatools_output_copyright_fprint(
	 stream );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the sccatools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_output_version_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream case
	 */
	sccatools_output_version_fprint(
	 NULL,
	 NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	sccatools_output_version_fprint(
	 stream,
	 NULL );

	sccatools_output_version_fprint(
	 stream,
	 "test" );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the sccatools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_output_version_detailed_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream case
	 */
	sccatools_output_version_detailed_fprint(
	 NULL,
	 NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	SCCA_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	sccatools_output_version_detailed_fprint(
	 stream,
	 NULL );

	sccatools_output_version_detailed_fprint(
	 stream,
	 "test" );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

#if defined( SCCA_TEST_FUNCTION_HOOKS )

/* Tests the sccatools_output_initialize function with setvbuf failing
 * Returns 1 if successful or 0 if not
 */
int scca_test_tools_output_initialize_with_setvbuf_errors(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

	/* Test setvbuf failing for stdout and stderr
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		scca_test_setvbuf_attempts_before_fail = test_number;

		result = sccatools_output_initialize(
		          _IONBF,
		          &error );

		if( scca_test_setvbuf_attempts_before_fail != -1 )
		{
			scca_test_setvbuf_attempts_before_fail = -1;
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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( SCCA_TEST_FUNCTION_HOOKS ) */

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
	 "sccatools_output_initialize",
	 scca_test_tools_output_initialize );

	SCCA_TEST_RUN(
	 "sccatools_output_copyright_fprint",
	 scca_test_tools_output_copyright_fprint );

	SCCA_TEST_RUN(
	 "sccatools_output_version_fprint",
	 scca_test_tools_output_version_fprint );

	SCCA_TEST_RUN(
	 "sccatools_output_version_detailed_fprint",
	 scca_test_tools_output_version_detailed_fprint );

#if defined( SCCA_TEST_FUNCTION_HOOKS )

	SCCA_TEST_RUN(
	 "sccatools_output_initialize",
	 scca_test_tools_output_initialize_with_setvbuf_errors );

#endif /* defined( SCCA_TEST_FUNCTION_HOOKS ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}


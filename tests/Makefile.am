AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCDIRECTORY_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFCACHE_CPPFLAGS@ \
	@LIBFDATA_CPPFLAGS@ \
	@LIBFDATETIME_CPPFLAGS@ \
	@LIBFGUID_CPPFLAGS@ \
	@LIBFVALUE_CPPFLAGS@ \
	@LIBFWEVT_CPPFLAGS@ \
	@LIBFWNT_CPPFLAGS@ \
	@LIBEXE_CPPFLAGS@ \
	@LIBREGF_CPPFLAGS@ \
	@LIBWRC_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBEVTX_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

if HAVE_PYTHON_TESTS
check_AUTOTESTS += test_python_module
endif

check_SCRIPTS = \
	pyevtx_test_file.py \
	pyevtx_test_support.py

check_PROGRAMS = \
	evtx_test_chunk \
	evtx_test_chunks_table \
	evtx_test_debug \
	evtx_test_error \
	evtx_test_file \
	evtx_test_io_handle \
	evtx_test_notify \
	evtx_test_record \
	evtx_test_record_values \
	evtx_test_support \
	evtx_test_template_definition \
	evtx_test_tools_evtxinput \
	evtx_test_tools_export_handle \
	evtx_test_tools_getopt \
	evtx_test_tools_info_handle \
	evtx_test_tools_log_handle \
	evtx_test_tools_message_handle \
	evtx_test_tools_message_string \
	evtx_test_tools_output \
	evtx_test_tools_path_handle \
	evtx_test_tools_registry_file \
	evtx_test_tools_resource_file \
	evtx_test_tools_signal

evtx_test_chunk_SOURCES = \
	evtx_test_chunk.c \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_functions.c evtx_test_functions.h \
	evtx_test_libbfio.h \
	evtx_test_libcerror.h \
	evtx_test_libclocale.h \
	evtx_test_libevtx.h \
	evtx_test_libuna.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_unused.h

evtx_test_chunk_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_chunks_table_SOURCES = \
	evtx_test_chunks_table.c \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_functions.c evtx_test_functions.h \
	evtx_test_libbfio.h \
	evtx_test_libcerror.h \
	evtx_test_libclocale.h \
	evtx_test_libevtx.h \
	evtx_test_libuna.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_unused.h

evtx_test_chunks_table_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_debug_SOURCES = \
	evtx_test_debug.c \
	evtx_test_libbfio.h \
	evtx_test_libcerror.h \
	evtx_test_libevtx.h \
	evtx_test_macros.h \
	evtx_test_unused.h

evtx_test_debug_LDADD = \
	@LIBBFIO_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_error_SOURCES = \
	evtx_test_error.c \
	evtx_test_libevtx.h \
	evtx_test_macros.h \
	evtx_test_unused.h

evtx_test_error_LDADD = \
	../libevtx/libevtx.la

evtx_test_file_SOURCES = \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_file.c \
	evtx_test_functions.c evtx_test_functions.h \
	evtx_test_getopt.c evtx_test_getopt.h \
	evtx_test_libbfio.h \
	evtx_test_libcerror.h \
	evtx_test_libclocale.h \
	evtx_test_libcnotify.h \
	evtx_test_libevtx.h \
	evtx_test_libuna.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_unused.h

evtx_test_file_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

evtx_test_io_handle_SOURCES = \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_functions.c evtx_test_functions.h \
	evtx_test_io_handle.c \
	evtx_test_libbfio.h \
	evtx_test_libcerror.h \
	evtx_test_libclocale.h \
	evtx_test_libevtx.h \
	evtx_test_libuna.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_unused.h

evtx_test_io_handle_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_notify_SOURCES = \
	evtx_test_function_hooks.c evtx_test_function_hooks.h \
	evtx_test_libcerror.h \
	evtx_test_libevtx.h \
	evtx_test_macros.h \
	evtx_test_notify.c \
	evtx_test_unused.h

evtx_test_notify_LDADD = \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_record_SOURCES = \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_functions.c evtx_test_functions.h \
	evtx_test_libbfio.h \
	evtx_test_libcerror.h \
	evtx_test_libclocale.h \
	evtx_test_libevtx.h \
	evtx_test_libuna.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_record.c \
	evtx_test_unused.h

evtx_test_record_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_record_values_SOURCES = \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_libcerror.h \
	evtx_test_libevtx.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_record_values.c \
	evtx_test_unused.h

evtx_test_record_values_LDADD = \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_support_SOURCES = \
	evtx_test_functions.c evtx_test_functions.h \
	evtx_test_getopt.c evtx_test_getopt.h \
	evtx_test_libbfio.h \
	evtx_test_libcerror.h \
	evtx_test_libclocale.h \
	evtx_test_libcnotify.h \
	evtx_test_libevtx.h \
	evtx_test_libuna.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_support.c \
	evtx_test_unused.h

evtx_test_support_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_template_definition_SOURCES = \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_libcerror.h \
	evtx_test_libevtx.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_template_definition.c \
	evtx_test_unused.h

evtx_test_template_definition_LDADD = \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_evtxinput_SOURCES = \
	../evtxtools/evtxinput.c ../evtxtools/evtxinput.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_tools_evtxinput.c \
	evtx_test_unused.h

evtx_test_tools_evtxinput_LDADD = \
	@LIBCERROR_LIBADD@

evtx_test_tools_export_handle_SOURCES = \
	../evtxtools/evtxinput.c ../evtxtools/evtxinput.h \
	../evtxtools/export_handle.c ../evtxtools/export_handle.h \
	../evtxtools/log_handle.c ../evtxtools/log_handle.h \
	../evtxtools/message_handle.c ../evtxtools/message_handle.h \
	../evtxtools/message_string.c ../evtxtools/message_string.h \
	../evtxtools/path_handle.c ../evtxtools/path_handle.h \
	../evtxtools/registry_file.c ../evtxtools/registry_file.h \
	../evtxtools/resource_file.c ../evtxtools/resource_file.h \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_tools_export_handle.c \
	evtx_test_unused.h

evtx_test_tools_export_handle_LDADD = \
	@LIBWRC_LIBADD@ \
	@LIBREGF_LIBADD@ \
	@LIBEXE_LIBADD@ \
	@LIBFWEVT_LIBADD@ \
	@LIBFVALUE_LIBADD@ \
	@LIBFWNT_LIBADD@ \
	@LIBFGUID_LIBADD@ \
	@LIBFDATETIME_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBCDIRECTORY_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_getopt_SOURCES = \
	../evtxtools/evtxtools_getopt.c ../evtxtools/evtxtools_getopt.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_tools_getopt.c \
	evtx_test_unused.h

evtx_test_tools_getopt_LDADD = \
	@LIBCNOTIFY_LIBADD@

evtx_test_tools_info_handle_SOURCES = \
	../evtxtools/evtxinput.c ../evtxtools/evtxinput.h \
	../evtxtools/info_handle.c ../evtxtools/info_handle.h \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_tools_info_handle.c \
	evtx_test_unused.h

evtx_test_tools_info_handle_LDADD = \
	@LIBCLOCALE_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_log_handle_SOURCES = \
	../evtxtools/log_handle.c ../evtxtools/log_handle.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_tools_log_handle.c \
	evtx_test_unused.h

evtx_test_tools_log_handle_LDADD = \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_message_handle_SOURCES = \
	../evtxtools/message_handle.c ../evtxtools/message_handle.h \
	../evtxtools/message_string.c ../evtxtools/message_string.h \
	../evtxtools/resource_file.c ../evtxtools/resource_file.h \
	../evtxtools/path_handle.c ../evtxtools/path_handle.h \
	../evtxtools/registry_file.c ../evtxtools/registry_file.h \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_tools_message_handle.c \
	evtx_test_unused.h

evtx_test_tools_message_handle_LDADD = \
	@LIBWRC_LIBADD@ \
	@LIBREGF_LIBADD@ \
	@LIBEXE_LIBADD@ \
	@LIBFWEVT_LIBADD@ \
	@LIBFVALUE_LIBADD@ \
	@LIBFWNT_LIBADD@ \
	@LIBFGUID_LIBADD@ \
	@LIBFDATETIME_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBCDIRECTORY_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_message_string_SOURCES = \
	../evtxtools/message_string.c ../evtxtools/message_string.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_tools_message_string.c \
	evtx_test_unused.h

evtx_test_tools_message_string_LDADD = \
	@LIBWRC_LIBADD@ \
	@LIBEXE_LIBADD@ \
	@LIBFWEVT_LIBADD@ \
	@LIBFVALUE_LIBADD@ \
	@LIBFWNT_LIBADD@ \
	@LIBFGUID_LIBADD@ \
	@LIBFDATETIME_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_output_SOURCES = \
	../evtxtools/evtxtools_output.c ../evtxtools/evtxtools_output.h \
	evtx_test_function_hooks.c evtx_test_function_hooks.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_tools_output.c \
	evtx_test_unused.h

evtx_test_tools_output_LDADD = \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

evtx_test_tools_path_handle_SOURCES = \
	../evtxtools/path_handle.c ../evtxtools/path_handle.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_tools_path_handle.c \
	evtx_test_unused.h

evtx_test_tools_path_handle_LDADD = \
	@LIBCDIRECTORY_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_registry_file_SOURCES = \
	../evtxtools/registry_file.c ../evtxtools/registry_file.h \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_tools_registry_file.c \
	evtx_test_unused.h

evtx_test_tools_registry_file_LDADD = \
	@LIBREGF_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBCDIRECTORY_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_resource_file_SOURCES = \
	../evtxtools/message_string.c ../evtxtools/message_string.h \
	../evtxtools/resource_file.c ../evtxtools/resource_file.h \
	evtx_test_data.c evtx_test_data.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_memory.c evtx_test_memory.h \
	evtx_test_tools_resource_file.c \
	evtx_test_unused.h

evtx_test_tools_resource_file_LDADD = \
	@LIBWRC_LIBADD@ \
	@LIBEXE_LIBADD@ \
	@LIBFWEVT_LIBADD@ \
	@LIBFVALUE_LIBADD@ \
	@LIBFWNT_LIBADD@ \
	@LIBFGUID_LIBADD@ \
	@LIBFDATETIME_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

evtx_test_tools_signal_SOURCES = \
	../evtxtools/evtxtools_signal.c ../evtxtools/evtxtools_signal.h \
	evtx_test_function_hooks.c evtx_test_function_hooks.h \
	evtx_test_libcerror.h \
	evtx_test_macros.h \
	evtx_test_tools_signal.c \
	evtx_test_unused.h

evtx_test_tools_signal_LDADD = \
	../libevtx/libevtx.la \
	@LIBCERROR_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libevtx.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libevtx

test_inputs_pyevtx.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) pyevtx

test_inputs_evtxinfo.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) evtxinfo

test_inputs_evtxexport.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) evtxexport

test_inputs_evtxexport_xml.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) evtxexport_xml

test_library: \
	package.m4 \
	test_inputs_libevtx.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_python_module: \
	package.m4 \
	test_inputs_pyevtx.at \
	test_macros.at \
	test_python_module.at

test_tools: \
	package.m4 \
	test_inputs_evtxexport.at \
	test_inputs_evtxexport_xml.at \
	test_inputs_evtxinfo.at \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	$(check_SCRIPTS) \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_python_module.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	notify_stream.log \
	test_inputs_*.at

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in


TOP = ../..
include $(TOP)/Makefile
SRC = $(TOPSRC)/tests/tests2
VPATH = $(SRC)

TESTS = $(patsubst %.c,%.test,\
    $(sort $(notdir $(wildcard $(SRC)/??_*.c)))\
    $(sort $(notdir $(wildcard $(SRC)/???_*.c))))

# some tests do not pass on all platforms, remove them for now
SKIP = 34_array_assignment.test # array assignment is not in C standard
ifndef CONFIG_WIN32
 SKIP += 194_win32_build.test 201_pe_named_sections.test
endif
ifeq (,$(filter x86_64,$(ARCH)))
 SKIP += 85_asm-outside-function.test # x86 asm
 SKIP += 127_asm_goto.test    # hardcodes x86 asm
endif
ifeq ($(CONFIG_backtrace),no)
 SKIP += 113_btdll.test
 CONFIG_bcheck = no
# no bcheck without backtrace
endif
ifeq ($(CONFIG_bcheck),no)
 SKIP += 112_backtrace.test
 SKIP += 114_bound_signal.test
 SKIP += 115_bound_setjmp.test
 SKIP += 116_bound_setjmp2.test
 SKIP += 117_builtins.test
 SKIP += 126_bound_global.test
 SKIP += 132_bound_test.test
endif
ifeq ($(CONFIG_dll),no)
 SKIP += 113_btdll.test # no shared lib support yet
 SKIP += 147_tls_shared.test
 SKIP += 148_linker_symbols.test
endif
ifneq (-$(ARCH)-,-x86_64-)
 SKIP += 147_tls_shared.test # initial-exec TLS only implemented on x86_64
endif
ifeq (-$(findstring gcc,$(CC))-,--)
 SKIP += $(patsubst %.expect,%.test,$(GEN-ALWAYS))
 SKIP += 159_eh_frame_dwarf.test
 SKIP += 160_r_eh_frame.test
endif
ifneq (-$(ARCH)-,-x86_64-)
 SKIP += 159_eh_frame_dwarf.test
 SKIP += 160_r_eh_frame.test
endif
ifneq (-$(TARGETOS)-,-Linux-)
 SKIP += 159_eh_frame_dwarf.test
 SKIP += 160_r_eh_frame.test
 SKIP += 170_pie.test
 SKIP += 217_shared_hidden.test
endif
ifneq (-$(TARGETOS)-$(ARCH)-,-Linux-x86_64-)
 SKIP += 212_run_pie_data.test
 SKIP += 213_mixed_struct_abi.test
endif
ifeq ($(CONFIG_musl),yes)
 SKIP += 212_run_pie_data.test
 SKIP += 165_math_c99.test # remquol() in musl is wrong
 SKIP += 183_getopt_libgen.test # getopt() in musl behaves differently
endif
ifeq ($(shell command -v readelf),)
 SKIP += 159_eh_frame_dwarf.test
endif
ifeq ($(shell command -v nm),)
 SKIP += 159_eh_frame_dwarf.test
endif
ifeq (-$(CONFIG_WIN32)-,-yes-)
 SKIP += 106_versym.test # No pthread support
 SKIP += 114_bound_signal.test # No pthread support
 SKIP += 147_tls_shared.test # no ELF shared library TLS
 SKIP += 148_linker_symbols.test # ELF linker tests
endif
ifeq ($(CONFIG_OSX),yes)
 SKIP += 147_tls_shared.test # no TLS shared libraries on Mach-O
 SKIP += 148_linker_symbols.test # ELF linker tests
endif
ifneq ($(CONFIG_OSX),yes)
 SKIP += 230_macho_dynamic_lookup.test 231_macho_linker_options.test
endif
ifeq ($(CONFIG_pie),yes)
 SKIP += 148_linker_symbols.test # PIE executables do not use copy relocations
endif
ifneq (-$(ARCH)-,-arm64-)
 SKIP += 138_arm64_encoding.test
 SKIP += 139_arm64_errors.test
 SKIP += 140_arm64_extasm.test
 SKIP += 219_arm64_asm_regs.test
 SKIP += 220_arm64_addsub_forms.test
endif
ifneq (-$(ARCH)-,-x86_64-)
 SKIP += 221_x86_asm_constraints.test 222_x86_asm_loop_fwd.test 223_x86_asm_extern.test
endif
ifneq (-$(ARCH)-$(CONFIG_WIN32)-,-x86_64-yes-)
 SKIP += 192_win64_intrin.test
endif
ifneq (-$(CONFIG_WIN32)-,-yes-)
 SKIP += 164_declspec_thread.test # PE only
 SKIP += 166_win32_time.test
 SKIP += 244_win32_ucrt.test
 SKIP += 245_win32_dll_atexit.test
 SKIP += 169_win32_image.test
 SKIP += 172_win32_random.test
 SKIP += 174_win32_api.test
 SKIP += 182_win32_headers.test
 SKIP += 184_win32_setjmp.test
 SKIP += 186_win32_dirent.test
 SKIP += 188_run_dll.test
 SKIP += 189_crt_fmode.test
 SKIP += 202_win32_backtrace.test
endif
ifeq ($(CONFIG_backtrace),no)
 SKIP += 202_win32_backtrace.test
endif
187_link_group.test: T1 = ( \
    $(TCC) -c -DA $1 -o $*_a.o && $(TCC_LOCAL) -ar rcs $*_a.a $*_a.o && \
    $(TCC) -c -DB $1 -o $*_b.o && $(TCC_LOCAL) -ar rcs $*_b.a $*_b.o && \
    $(TCC) $1 -Wl,--start-group $*_b.a $*_a.a -Wl,--end-group -o $*.exe && \
    ./$*.exe && rm -f $*_a.* $*_b.* $*.exe )

ifeq ($(CONFIG_WIN32),yes)
 SKIP += 190_link_group_shared.test # ELF/Mach-O shared library in a group
endif
ifeq ($(CONFIG_OSX),yes)
GROUP_DYLIB_EXT = dylib
else
GROUP_DYLIB_EXT = so
endif
190_link_group_shared.test: T1 = ( \
    $(TCC) -shared -DLIB $1 -o lib$*.$(GROUP_DYLIB_EXT) && \
    $(TCC) $1 -Wl,--start-group ./lib$*.$(GROUP_DYLIB_EXT) -Wl,--end-group -o $*.exe && \
    LD_LIBRARY_PATH=. ./$*.exe && rm -f lib$*.$(GROUP_DYLIB_EXT) $*.exe )

188_run_dll.test: T1 = ( \
    mkdir -p $*.d && $(TCC) -shared -DDLL $1 -o $*.d/$*.dll && \
    $(TCC) -L$*.d -l$* -run $1 && rm -rf $*.d )

245_win32_dll_atexit.test: T1 = ( \
    mkdir -p $*.d && $(TCC) -shared -DDLL $1 -o $*.d/$*.dll && \
    $(TCC) $1 -o $*.d/$*.exe && ./$*.d/$*.exe && rm -rf $*.d )

# Some tests might need arguments
ARGS =
31_args.test : ARGS = arg1 arg2 arg3 arg4 arg5
46_grep.test : ARGS = '[^* ]*[:a:d: ]+\:\*-/: $$' $(SRC)/46_grep.c

# And some tests don't test the right thing with -run
NORUN =
42_function_pointer.test : NORUN = true

# Some tests might need different flags
FLAGS =
76_dollars_in_identifiers.test : FLAGS += -fdollars-in-identifiers
ifneq (-$(CONFIG_WIN32)-,-yes-)
22_floating_point.test: FLAGS += -lm
24_math_library.test: FLAGS += -lm
165_math_c99.test: FLAGS += -lm
199_math_special.test: FLAGS += -lm
endif

# These tests run several snippets from the same file one by one
60_errors_and_warnings.test : FLAGS += -dt
197_c11_required.test : FLAGS += -std=c11
244_win32_ucrt.test : FLAGS += -std=c11
96_nodata_wanted.test : FLAGS += -dt
139_arm64_errors.test : FLAGS += -dt
158_const_member_assignment.test : FLAGS += -dt
229_parser_errors.test : FLAGS += -dt
156_typeof_unqual.test : FLAGS += -Wall -Werror
156_typeof_unqual.test : GEN = $(GEN-TCC)

GEN-ALWAYS =
# GEN-ALWAYS += 95_bitfields.expect # does not work

# using the ms compiler for the really ms-compatible bitfields
95_bitfields_ms.test : GEN = $(GEN-MSC)

# this test compiles/links two files:
104_inline.test : FLAGS += $(subst 104,104+,$1)
104_inline.test : GEN = $(GEN-TCC)

# this test needs two files, and we want to invoke the linker
120_alias.test : FLAGS += $(subst 120,120+,$1)
120_alias.test : GEN = $(GEN-TCC)
120_alias.test : NORUN = true

# this test needs pthread
106_versym.test: FLAGS += -pthread
106_versym.test: NORUN = true

# constructor/destructor
108_constructor.test: NORUN = true

112_backtrace.test: FLAGS += -dt -b
112_backtrace.test 113_btdll.test 126_bound_global.test: FILTER += \
    -e 's;[0-9A-Fa-fx]\{5,\};........;g' \
    -e 's;0x[0-9A-Fa-f]\{1,\};0x?;g'

# this test creates two DLLs and an EXE
113_btdll.test: T1 = \
    $(TCC) -bt $1 -shared -D DLL=1 -o a1$(DLLSUF) && \
    $(TCC) -bt $1 -shared -D DLL=2 -o a2$(DLLSUF) && \
    $(TCC) -bt $1 a1$(DLLSUF) a2$(DLLSUF) -Wl,-rpath=. -o $*.exe && \
    ./$*.exe

114_bound_signal.test: FLAGS += -b
114_bound_signal.test: NORUN = true # tcc -run does not support fork and -b and SELINUX
236_va_arg_nostdlib.test: NORUN = true
236_va_arg_nostdlib.test: T1 = $(TCC) -nostdlib -Wl,-e,main $1 -ltcc1 -o $*.exe
235_bound_strlen_unterminated.test: FLAGS += -b
235_bound_strlen_unterminated.test: FILTER += -e 's;pointer [0-9A-Fa-fx]*;pointer ADDR;'
115_bound_setjmp.test: FLAGS += -b
116_bound_setjmp2.test: FLAGS += -b
117_builtins.test: T1 = ( $(TCC) -run $1 && $(TCC) -b -run $1 )
ifneq ($(CONFIG_bcheck),no)
121_struct_return.test: FLAGS += -b
122_vla_reuse.test: FLAGS += -b
171_bound_vla_scope.test: FLAGS += -b
endif
125_atomic_misc.test: FLAGS += -dt
124_atomic_counter.test: FLAGS += -pthread
126_bound_global.test: FLAGS += -b
202_win32_backtrace.test: T1 = ( $(TCC) -bt -run $1; \
    $(TCC) -bt $1 -o $*.exe && ./$*.exe; rm -f $*.exe )
202_win32_backtrace.test: FILTER += -e '/???/d' # system DLLs
126_bound_global.test: NORUN = true
128_run_atexit.test: FLAGS += -dt
239_stddef_need.test: FLAGS += -dt
132_bound_test.test: FLAGS += -b
140_arm64_extasm.test: GEN = $(GEN-TCC)
205_eof_member_access.test: GEN = $(GEN-TCC)
207_char_const_unsigned.test: FLAGS += -funsigned-char

# TLS needs executable and pthread, not -run
144_tls.test: FLAGS += -pthread
144_tls.test: NORUN = true
201_pe_named_sections.test: NORUN = true
201_pe_named_sections.test: T1 = ( $(TCC) $1 -o $*.exe && ./$*.exe && rm -f $*.exe )
196_tls_exe.test: FLAGS += -pthread
196_tls_exe.test: NORUN = true # no thread-local storage with -run on Mach-O
226_thread_tentative.test: NORUN = true

164_declspec_thread.test: FLAGS += -pthread
164_declspec_thread.test: NORUN = true

# Verify that undefined TLS symbols in TCC objects work with the system linker.
# (note: '$*' is '146_tls_extern' here)
146_tls_extern.test: T1 = \
	$(TCC) -c $1 -o $*-main.o && \
	$(TCC) -c $1 -DDEFS -o $*-defs.o && \
	$(CC) -no-pie -Wl,-z,noexecstack $*-main.o $*-defs.o -o $*.exe && \
	./$*.exe
ifeq (-$(CONFIG_WIN32)-,-yes-)
146_tls_extern.test : CC=$(TCC)
endif
ifeq ($(CONFIG_OSX),yes)
146_tls_extern.test : CC=$(TCC)
endif

# Link an object from the system compiler
240_gotpcrel_addend.test: T1 = \
	$(CC) -fPIC -DDEFS -c $1 -o $*-defs.o && $(TCC) $1 $*-defs.o -o $*.exe && ./$*.exe
ifneq (-$(ARCH)-$(TARGETOS)-,-x86_64-Linux-)
 SKIP += 240_gotpcrel_addend.test 241_static_exe.test 243_thin_archive.test
endif

# One member is outside the directory of the archive
243_thin_archive.test: T1 = ( \
	rm -rf $*.dir && mkdir $*.dir && \
	$(TCC) -DA -c $1 -o $*-a.o && $(TCC) -DB -c $1 -o $*.dir/b.o && \
	$(AR) rcsT $*.dir/lib.a $*-a.o $*.dir/b.o && \
	$(TCC) $1 $*.dir/lib.a -o $*.exe && ./$*.exe && \
	$(TCC) $1 -Wl,-whole-archive $*.dir/lib.a -o $*.exe && ./$*.exe; \
	rm -rf $*.dir )

241_static_exe.test: FLAGS += -static -pthread
241_static_exe.test: NORUN = true

# Check TLS access from a TCC linked executable to a shared library.
147_tls_shared.test: T1 = \
	$(TCC) -c $1 -o $*-main.o && \
	$(TCC) -DDEFS -shared -fPIC $1 -o $*-defs.so && \
	$(TCC) -no-pie -Wl,-rpath=. -o $*.exe $*-main.o $*-defs.so && \
	./$*.exe

# Check ELF linker symbols
148_linker_symbols.test: T1 = \
	for T in 1 2 3 4 5 6; do \
	  echo; echo "--- TEST $$T ---"; F=$*-$$T; \
	  $(TCC) $1 -DTEST=$$T+100 -c -fcommon -o $$F.o && \
	  $(TCC) $1 -DTEST=$$T+200 -shared -o $$F.so -fPIC && \
	  $(TCC) $1 -DTEST=$$T -Wl,-rpath=. -o $$F.exe $$F.o $$F.so -no-pie && \
	  ./$$F.exe; \
	done
148_linker_symbols.test: GEN=$(T1)

# Link a TCC object with multiple functions using the system linker, and
# check that the DWARF low_pc values are different (RELA addends).
169_win32_image.test: T1 = ( $(TCC) $1 -o $*.exe && ./$*.exe && rm -f $*.exe )
172_win32_random.test: FLAGS += -lbcrypt
173_c23.test: T1 = ( $(TCC) -std=c23 -run $1 && $(TCC) -run $1 )
174_win32_api.test: FLAGS += -lsynchronization
175_c23_decl.test: FLAGS += -std=c23
176_c23_pp.test: FLAGS += -std=c23
177_c23_tags.test: FLAGS += -std=c23
178_unicode_literals.test: FLAGS += -std=c23
180_bitint.test: FLAGS += -std=c23
181_c23_errors.test: FLAGS += -dt -std=c23
170_pie.test: T1 = ( \
	$(TCC) $1 -o $*.exe && ./$*.exe && \
	$(TCC) -pie $1 -o $*.exe && ./$*.exe && \
	$(TCC) -no-pie $1 -o $*.exe && ./$*.exe && \
	$(TCC) -pie -g -b $1 -o $*.exe && ./$*.exe && \
	$(CC) -O1 -fPIE -c $1 -o $*.o && $(TCC) -pie $*.o -o $*.exe && ./$*.exe && \
	$(CC) -O1 -fno-pie -c $1 -o $*.o && $(TCC) -no-pie $*.o -o $*.exe && ./$*.exe && \
	rm -f $*.exe $*.o )
217_shared_hidden.test: T1 = ( \
	$(TCC) -DDLL -shared $1 -o $*.so && \
	$(TCC) -Wl,-rpath=. $1 $*.so -o $*.exe && ./$*.exe; \
	$(TCC) -DDLL -shared -Wl,-Bsymbolic $1 -o $*.so && ./$*.exe; \
	rm -f $*.exe $*.so )
212_run_pie_data.test: T1 = ( \
	$(CC) -fPIC -DHELPER -c $1 -o $*.o && $(TCC) $*.o -run $1; \
	$(CC) -fPIE -DHELPER -c $1 -o $*.o && $(TCC) $*.o -run $1; \
	rm -f $*.o )
213_mixed_struct_abi.test: T1 = ( \
	$(CC) -fPIE -DHELPER -c $1 -o $*.host.o && \
	$(TCC) $*.host.o -run $1 && \
	$(TCC) -DHELPER -c $1 -o $*.tcc.o && \
	$(CC) -c $1 -o $*.main.o && \
	$(CC) $*.main.o $*.tcc.o $(TOP)/libtcc1.a -o $*.exe && ./$*.exe && \
	rm -f $*.host.o $*.tcc.o $*.main.o $*.exe )
159_eh_frame_dwarf.test: T1 = \
	$(TCC) -gdwarf -c $1 -o $*.o && \
	$(CC) -no-pie $*.o -o $*.exe && \
	./$*.exe && \
	f=$$(nm $*.exe | awk '$$2=="T" && $$3=="f"{print $$1; exit}' | sed 's/^0*//') && \
	g=$$(nm $*.exe | awk '$$2=="T" && $$3=="g"{print $$1; exit}' | sed 's/^0*//') && \
	low=$$(readelf --debug-dump=info $*.exe | sed -n 's/.*DW_AT_low_pc *: *0x//p' | sed 's/^0*//' | sort -u) && \
	echo "$$low" | grep -qx "$$f" && \
	echo "$$low" | grep -qx "$$g" && \
	echo OK

216_failed_link.test: T1 = ( $(TCC) $1 -o $*.exe 2>/dev/null; \
    test -e $*.exe || echo "no output file" )

# Build a relocatable object from two translation units and link it with
# the system linker.  There must be only one .eh_frame terminator.
160_r_eh_frame.test: T1 = \
	$(TCC) -r $1 $(SRC)/r_eh_frame_2.c -o $*.o && \
	$(CC) -no-pie $*.o -o $*.exe && \
	./$*.exe

# Filter source directory in warnings/errors (out-of-tree builds)
FILTER = 2>&1 | sed -e 's,$(SRC)/,,g'

all test tests2.all: $(filter-out $(SKIP),$(TESTS))
	@$(MAKE) clean --no-print-directory -s

%.test: %.c %.expect
	@echo Test: $*...
	@$(call T1,$<) $(T3)

T1 = $(TCC) $(FLAGS) $(T2) $(ARGS)
T2 = $(if $(NORUN),$1 -o $*.exe && ./$*.exe,-run $1)
T3 = $(FILTER) >$*.output 2>&1 || true \
     && diff -Nbu $(filter %.expect,$^) $*.output \
     && rm -f $*.output $(filter $*.expect,$(GEN-ALWAYS))

# run single test and update .expect file, e.g. "make tests2.37+"
tests2.%+:
	@$(MAKE) $(call F2,$(call F1,$*)) --no-print-directory

# just run tcc to see the output, e.g. "make tests2.37-"
tests2.%-:
	@$(MAKE) $(call F1,$*) T3= --no-print-directory

# run single test, e.g. "make tests2.37"
tests2.%:
	@$(MAKE) $(call F1,$*) --no-print-directory

F1 = $(or $(filter $1_%,$(TESTS)),$1_???.test)
F2 = $1 UPDATE="$(patsubst %.test,%.expect,$1)"

# automatically generate .expect files with gcc:
%.expect :
	@echo Generating: $@
	@$(call GEN,$(SRC)/$*.c) $(FILTER) >$@ 2>&1
	@rm -f *.exe *.obj *.pdb

# using TCC for .expect if -dt in FLAGS
GEN = $(if $(filter -dt -bt -b,$(FLAGS)),$(GEN-TCC),$(GEN-CC))
GEN-CC = $(CC) -w -std=gnu99 $(FLAGS) $1 -o $*.exe && ./$*.exe $(ARGS)
GEN-TCC = $(T1)
GEN-MSC = $(MS-CC) $1 && ./$*.exe
MS-CC = cl

# tell make not to delete
.PRECIOUS: %.expect

# force .expect generation for these files
$(sort $(GEN-ALWAYS) $(UPDATE)) : force
force:

clean :
	rm -f fred.txt *.output *.o *.a *.exe *.dll *.dylib *.so *.def $(GEN-ALWAYS)

# Mach-O only: -undefined dynamic_lookup binds at run time
230_macho_dynamic_lookup.test: T1 = ( \
    $(TCC) -dynamiclib -DLIB $1 -o $*_lib.dylib && \
    $(TCC) -Wl,-undefined,dynamic_lookup -Wl,-no_pie $1 -o $*.exe && \
    DYLD_INSERT_LIBRARIES=./$*_lib.dylib ./$*.exe && rm -f $*_lib.dylib $*.exe )

231_macho_linker_options.test: T1 = ( \
    $(TCC) -c -DLIB $1 -o $*_lib.o && $(TCC_LOCAL) -ar rcs $*_lib.a $*_lib.o && \
    $(TCC) -Wl,-no_pie -Wl,-single_module -force_load $*_lib.a $1 -o $*.exe && \
    ./$*.exe && rm -f $*_lib.* $*.exe )

232_allow_multiple_definition.test: T1 = ( \
    $(TCC) -c $1 -o $*_a.o && $(TCC) -c -DB $1 -o $*_b.o && \
    $(TCC) -Wl,--allow-multiple-definition $*_a.o $*_b.o -o $*.exe && \
    ./$*.exe && rm -f $*_a.o $*_b.o $*.exe )

233_dep_target_and_wp_split.test: T1 = ( \
    $(TCC) -MD -MT foo.o -MF $*.d -c $1 -o $*.o && grep -o '^foo.o:' $*.d && \
    $(TCC) -Wp,-MMD,-MF,$*_w.d -c $1 -o $*.o && grep -o '^$*.o:' $*_w.d && \
    rm -f $*.d $*_w.d $*.o )

234_xlinker_option.test: T1 = ( \
    $(TCC) -Xlinker -export-dynamic $1 -o $*.exe && ./$*.exe && rm -f $*.exe )

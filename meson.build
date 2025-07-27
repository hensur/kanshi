project(
	'kanshi',
	'c',
	version: '1.8.0',
	license: 'MIT',
	meson_version: '>=0.59.0',
	default_options: [
		'c_std=c11',
		'warning_level=3',
		'werror=true',
		'wrap_mode=nodownload',
	],
)

cc = meson.get_compiler('c')

add_project_arguments(cc.get_supported_arguments([
	'-Wundef',
	'-Wlogical-op',
	'-Wmissing-include-dirs',
	'-Wold-style-definition',
	'-Wpointer-arith',
	'-Winit-self',
	'-Wfloat-equal',
	'-Wstrict-prototypes',
	'-Wredundant-decls',
	'-Wimplicit-fallthrough=2',
	'-Wendif-labels',
	'-Wstrict-aliasing=2',
	'-Woverflow',
	'-Wformat=2',

	'-Wno-missing-braces',
	'-Wno-missing-field-initializers',
	'-Wno-unused-parameter',
]), language: 'c')

wayland_client = dependency('wayland-client')
scfg = dependency('scfg', fallback: 'libscfg')
varlink = dependency('libvarlink', required: get_option('ipc'))
vali = dependency('vali', required: get_option('ipc'), fallback: 'vali')

add_project_arguments([
	'-D_POSIX_C_SOURCE=200809L',
	'-DKANSHI_VERSION="@0@"'.format(meson.project_version()),
	'-DKANSHI_HAS_VARLINK=@0@'.format(varlink.found().to_int()),
	'-DKANSHI_HAS_VALI=@0@'.format(vali.found().to_int()),
], language: 'c')

subdir('protocol')

kanshi_deps = [
	wayland_client,
	scfg,
]

kanshi_srcs = [
	'event-loop.c',
	'main.c',
	'config.c',
	'ipc-addr.c',
]

if varlink.found()
	kanshi_deps += varlink
	kanshi_srcs += ['ipc.c', 'ipc-addr.c']
endif

if vali.found()
	ipc_gen = custom_target(
		'ipc_gen',
		command: [vali.get_variable('tool'), 'generate', '--prefix=ipc', '@INPUT@', '@OUTPUT0@', '@OUTPUT1@'],
		input: 'fr.emersion.kanshi.varlink',
		output: ['ipc-gen.h', 'ipc-gen.c'],
	)
endif

executable(
	meson.project_name(),
	kanshi_srcs + protocols_src,
	include_directories: 'include',
	dependencies: kanshi_deps,
	install: true,
)

if vali.found()
	executable(
		meson.project_name() + 'ctl',
		[
			'ctl.c',
			'ipc-addr.c',
			ipc_gen,
		],
		include_directories: 'include',
		dependencies: [vali],
		install: true,
	)
endif

subdir('doc')

summary({
	'Man pages': scdoc.found(),
	'IPC': varlink.found() and vali.found(),
}, bool_yn: true)

#!/usr/bin/env python3
import os
import shutil
import sys
import tomllib
from datetime import datetime
from pathlib import Path

CONFIG = {}

try:
	with open('localconfig.toml', 'rb') as f:
		CONFIG = tomllib.load(f)
except FileNotFoundError:
	with open('localconfig.toml', 'w') as f:
		f.write("""[android]
ndk_path = \"<PUT YOUR NDK PATH HERE>\"\n""")
	
	print("Please edit localconfig.toml to have the correct values then run this build script again")
	sys.exit(1)

ndk_build = CONFIG["android"].get("ndk_path")

if not ndk_build:
	ndk_build = "ndk-build"
else:
	ndk_build = os.path.join(ndk_build, "ndk-build")

def is_outdated(src, dst):
	if not os.path.exists(dst): return True
	src_stat = os.stat(src)
	dst_stat = os.stat(dst)
	return src_stat.st_mtime > dst_stat.st_mtime

if "--help" in sys.argv:
	print(f"""{sys.argv[0]} [OPTIONS] -- build KatieMod

Options:
    --package           Package the final libs into a zip.
    --upgrade           Automatically upgrade apk open in apk editor studio
""")
	sys.exit()

# Regenerate version header
if is_outdated("RELEASE", "jni/KatieMod/version.h"):
	version = Path("RELEASE").read_text().strip()
	new_data = f"#define SHIM_VERSION \"{version}\"\n#define SHIM_VERSION_INT {version}\n"
	Path("jni/KatieMod/version.h").write_text(new_data)

game = "smashhit" #if "--game" not in sys.argv else sys.argv[sys.argv.index("--game")+1]

# Regenerate module enablement header
if is_outdated("jni/KatieMod/common/modules.txt", "jni/KatieMod/common/enablement.h"):
	with open("jni/KatieMod/common/modules.txt", "r") as f:
		enum = ""
		enables = ""
		pushenum = ""
		i = 0
		
		for line in f.readlines():
			name = line.strip().split()[0]
			
			if game in line:
				enum += f"\tKN_{name.upper()}_BIT = (1 << {i}),\n"
				enables += f"\tint knEnable{name}(lua_State *script);\\\n"
				enables += f"\tif ((gDisabledModules & KN_{name.upper()}_BIT) == 0) {{ knEnable{name}(script); }}\\\n"
				pushenum += f"\tknLuaPushEnum(script, KN_{name.upper()}_BIT);\\\n"
				i += 1
		
		Path("jni/KatieMod/common/enablement.h").write_text(f"""enum {{
{enum}}};

#define KNSHIM_ENABLE() \\
{enables}

#define KNSHIM_PUSH_ENABLE_ENUM() \\
{pushenum}""")

if "--clean" in sys.argv:
	status = os.system(f"{ndk_build} clean")
	
	if not status:
		status = os.system(f"bear -- {ndk_build}")
else:
	status = os.system(f"{ndk_build}")

if not status:
	if "--upgrade" in sys.argv:
		apks = os.listdir("/tmp/apk-editor-studio/apk")
		
		if len(apks) > 0:
			apk_path = f"/tmp/apk-editor-studio/apk/{apks[0]}"
			print(f"Upgrade apk at {apk_path}")
			shutil.copytree("./libs", f"{apk_path}/lib", dirs_exist_ok=True)
		else:
			print(f"No APKs to upgrade")
	
	if "--package" in sys.argv:
		version = Path("RELEASE").read_text().strip()
		print(f"Package release as version {version}...")
		shutil.make_archive(f"katielib-r{version}-libs", "zip", "./libs")

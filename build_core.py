import os
import sys
import argparse
import tomllib
from datetime import datetime
from pathlib import Path

def is_outdated(src, dst):
	if not os.path.exists(dst): return True
	src_stat = os.stat(src)
	dst_stat = os.stat(dst)
	return src_stat.st_mtime > dst_stat.st_mtime

# Regenerate module enablement header
def regenerate(t=""):
	t = f'_{t}' if t else ""
	
	if is_outdated(f"jni/KatieMod/common/modules{t}.txt", "jni/KatieMod/common/enablement.h"):
		with open(f"jni/KatieMod/common/modules{t}.txt", "r") as f:
			enum = ""
			enables = ""
			pushenum = ""
			i = 0
			
			for line in f.readlines():
				name = line.strip().split()[0]
				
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

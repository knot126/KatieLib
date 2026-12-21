#!/usr/bin/env python3

import os
import sys
import argparse
import tomllib
from datetime import datetime
from pathlib import Path

import build_core

def load_toml(path):
	with open(path, 'rb') as f:
		return tomllib.load(f)

def load_merged_tomls():
	glob = load_toml('config.toml')
	loc = load_toml('localconfig.toml')
	
	for key, value in loc.items():
		glob[key] = glob.get(key, {}) | loc[key]
	
	return glob

def load_config(target='linux'):
	conf = load_merged_tomls()
	return conf.get("generic", {}) | conf.get(target, {})

CONFIG = load_config()

def main():
	build_core.regenerate('pc')
	
	os.system(f"{CONFIG.get('compiler')} -Wall -fpic -shared -Xlinker --Bsymbolic -Xlinker --unresolved-symbols=report-all -m32 -g -I{CONFIG.get('yiploader_include')} -o '{CONFIG.get('output_dir')}/{CONFIG.get('filename')}' {' '.join([f'jni/KatieMod/{f}' for f in CONFIG.get('files')])} -lm")

if __name__ == "__main__":
	main()

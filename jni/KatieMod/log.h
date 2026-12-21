/**
 * Basic logging macros
 * 
 * -----------------------------------------------------------------------------
 * 
 * This file is part of KnShim. Copyright (c) 2024 - 2025 Knot126.
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#pragma once

#ifdef ANDROID

#include <android/log.h>

#define TAG "katielib"

#define LogI(...) __android_log_print(ANDROID_LOG_INFO, TAG, __VA_ARGS__)
#define LogW(...) __android_log_print(ANDROID_LOG_WARN, TAG, __VA_ARGS__)
#define LogE(...) __android_log_print(ANDROID_LOG_ERROR, TAG, __VA_ARGS__)
#define LogF(...) __android_log_print(ANDROID_LOG_FATAL, TAG, __VA_ARGS__)

#else

#include <stdio.h>
#include <stdarg.h>

#define KTL_MAX_LOG_SIZE 2048

static void __log__(const char *format, ...) {
	char errbuf[KTL_MAX_LOG_SIZE];
	va_list args;
	va_start(args, format);
	vsnprintf(errbuf, KTL_MAX_LOG_SIZE, format, args);
	va_end(args);
	printf("[KatieLib] %s\n", errbuf);
}

#define LogI __log__
#define LogW __log__
#define LogE __log__
#define LogF __log__

#endif

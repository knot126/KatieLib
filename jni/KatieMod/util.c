/**
 * Various utility functions that don't belong elsewhere.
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

#ifdef ANDROID
#include "extern/android_native_app_glue.h"
#include <sys/mman.h>
#endif

#include "log.h"

#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <pthread.h>

#include "util.h"

#define LOAD_LIBANDROID_FUNC(RET, NAME, SIG) RET (*NAME)SIG = dlsym(gLibAndroid, #NAME);

int KNGetDeviceSDK(void) {
	/**
	 * Get the SDK level of the device this app is running on. If less than 24,
	 * this returns -1.
	 */
	
#ifdef ANDROID
	LOAD_LIBANDROID_FUNC(int, android_get_device_api_level, (void));
	
	if (android_get_device_api_level) {
		return android_get_device_api_level();
	}
#endif
	
	return -1;
}

int KNGetAppSDK(void) {
	/**
	 * Get the target SDK of the currently running app. This may return -1 if
	 * the system is running target SDK less than 24.
	 */
	
#ifdef ANDROID
	LOAD_LIBANDROID_FUNC(int, android_get_application_target_sdk_version, (void));
	
	if (android_get_application_target_sdk_version) {
		return android_get_application_target_sdk_version();
	}
#endif
	
	return -1;
}

bool KNPreformInBackground(PthreadCallbackFunc func, void *arg) {
	/**
	 * Call func with argument as arg in a new background thread. It will be
	 * detached immidately.
	 */
	
	pthread_t thrd;
	
	int result = pthread_create(&thrd, NULL, func, arg);
	
	if (result) {
		return false;
	}
	
	pthread_detach(thrd);
	
	return true;
}

#ifdef ANDROID

#define JNI_EXCEPTION_ABORT(JNI, ...) {\
	if ((*JNI)->ExceptionCheck(JNI) == JNI_TRUE) {\
		(*JNI)->ExceptionDescribe(JNI);\
		LogF(__VA_ARGS__);\
		abort();\
	}\
}

static jmethodID jni_get_method_id(JNIEnv *jni, const char *className, const char *methodName, const char *methodSignature) {
	jclass theClass = (*jni)->FindClass(jni, className);
	
	JNI_EXCEPTION_ABORT(jni, "jni_get_method_id(%p, %s, %s, %s): Exception pending, fuck! Maybe the class wasn't found?", jni, className, methodName, methodSignature);
	
	jmethodID theMethod = (*jni)->GetMethodID(jni, theClass, methodName, methodSignature);
	
	JNI_EXCEPTION_ABORT(jni, "jni_get_method_id(%p, %s, %s, %s): Exception pending, fuck! Maybe the method wasn't found?", jni, className, methodName, methodSignature);
	
	return theMethod;
}

static jfieldID jni_get_field_id(JNIEnv *jni, const char *className, const char *fieldName, const char *fieldSignature) {
	jclass theClass = (*jni)->FindClass(jni, className);
	
	JNI_EXCEPTION_ABORT(jni, "jni_get_field_id(%p, %s, %s, %s): Exception pending, fuck! Maybe the class wasn't found?", jni, className, fieldName, fieldSignature);
	
	jfieldID theField = (*jni)->GetFieldID(jni, theClass, fieldName, fieldSignature);
	
	JNI_EXCEPTION_ABORT(jni, "jni_get_field_id(%p, %s, %s, %s): Exception pending, fuck! Maybe the method wasn't found?", jni, className, fieldName, fieldSignature);
	
	return theField;
}

#define DO_JNI_STUFF JavaVM *vm = gApp->activity->vm; \
	JNIEnv *jni = NULL;\
	\
	if ((*vm)->GetEnv(vm, (void **)&jni, JNI_VERSION_1_6) != JNI_OK) {\
		LogF("Getting JNI env didn't went ok");\
		abort();\
	}

#endif

float KNGetRefreshRate(void) {
	/**
	 * Get the default display's native framerate.
	 */
	
#ifdef ANDROID
	// Get JNI and current activity references (we shall need them later)
	JavaVM *vm = gApp->activity->vm;
	JNIEnv *jni = NULL;
	
	if ((*vm)->GetEnv(vm, (void **)&jni, JNI_VERSION_1_6) != JNI_OK) {
		LogF("JNI not okay, go fuck yourself :)");
		abort();
	}
	
	jobject nativeActivityInstance = gApp->activity->clazz;
	
	// Method ID for getSystemService
	jmethodID getSystemService = jni_get_method_id(jni, "android/app/NativeActivity", "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;");
	
	// Window string (needed for getSystemService)
	jstring window = (*jni)->NewStringUTF(jni, "window");
	
	JNI_EXCEPTION_ABORT(jni, "pending exception after creating window string");
	
	// getSystemService("window")
	jobject windowService = (*jni)->CallObjectMethod(jni, nativeActivityInstance, getSystemService, window);
	
	JNI_EXCEPTION_ABORT(jni, "pending exception after nativeActivityInstance.getSystemService('window')");
	
	// Method ID for getDefaultDisplay
	jmethodID getDefaultDisplay = jni_get_method_id(jni, "android/view/WindowManager", "getDefaultDisplay", "()Landroid/view/Display;");
	
	// .getDefaultDisplay()
	jobject defaultDisplay = (*jni)->CallObjectMethod(jni, windowService, getDefaultDisplay);
	
	JNI_EXCEPTION_ABORT(jni, "pending exception after windowService.getDefaultDisplay()");
	
	// Method ID for getRefreshRate
	jmethodID getRefreshRate = jni_get_method_id(jni, "android/view/Display", "getRefreshRate", "()F");
	
	// .getRefreshRate()
	float refreshRate = (*jni)->CallFloatMethod(jni, defaultDisplay, getRefreshRate);
	
	JNI_EXCEPTION_ABORT(jni, "pending exception after defaultDisplay.getRefreshRate()");
	
	return refreshRate;
#else
	return 60.0f; // for now
#endif
}

bool KNGetAppVersion(char *buffer, size_t maxSize) {
	/**
	 * Query the app's version string
	 */
	
#ifdef ANDROID
	JavaVM *vm = gApp->activity->vm;
	JNIEnv *jni = NULL;
	
	if ((*vm)->GetEnv(vm, (void **)&jni, JNI_VERSION_1_6) != JNI_OK) {
		LogF("JNI not okay, go fuck yourself :)");
		abort();
	}
	
	jobject nativeActivityInstance = gApp->activity->clazz;
	
	// Method IDs
	jmethodID getPackageName = jni_get_method_id(jni, "android/app/NativeActivity", "getPackageName", "()Ljava/lang/String;");
	jmethodID getPackageManager = jni_get_method_id(jni, "android/app/NativeActivity", "getPackageManager", "()Landroid/content/pm/PackageManager;");
	jmethodID getPackageInfo = jni_get_method_id(jni, "android/content/pm/PackageManager", "getPackageInfo", "(Ljava/lang/String;I)Landroid/content/pm/PackageInfo;");
	
	// Field ID
	jfieldID versionName = jni_get_field_id(jni, "android/content/pm/PackageInfo", "versionName", "Ljava/lang/String;");
	
	jobject packageName = (*jni)->CallObjectMethod(jni, nativeActivityInstance, getPackageName);
	JNI_EXCEPTION_ABORT(jni, "pending exception after nativeActivity.getPackageName()");
	
	jobject packageManager = (*jni)->CallObjectMethod(jni, nativeActivityInstance, getPackageManager);
	JNI_EXCEPTION_ABORT(jni, "pending exception after nativeActivity.getPackageManager()");
	
	jobject packageInfo = (*jni)->CallObjectMethod(jni, packageManager, getPackageInfo, packageName, 0);
	JNI_EXCEPTION_ABORT(jni, "pending exception after packageManager.getPackageInfo(packageName, 0)");
	
	jstring vn = (*jni)->GetObjectField(jni, packageInfo, versionName);
	JNI_EXCEPTION_ABORT(jni, "pending exception after vn = packageInfo.versionName");
	
	const char *theString = (*jni)->GetStringUTFChars(jni, vn, NULL);
	
	if (!theString) {
		buffer[0] = '\0';
		return false;
	}
	
	strncpy(buffer, theString, maxSize);
	
	(*jni)->ReleaseStringUTFChars(jni, vn, theString);
	
	return true;
#else
	return false;
#endif
}

char *KNGetPackageName(void) {
	/**
	 * Get app's package name
	 */
	
#ifdef ANDROID
	JavaVM *vm = gApp->activity->vm;
	JNIEnv *jni = NULL;
	
	if ((*vm)->GetEnv(vm, (void **)&jni, JNI_VERSION_1_6) != JNI_OK) {
		abort();
	}
	
	jobject activity = gApp->activity->clazz;
	
	jmethodID getPackageName = jni_get_method_id(jni, "android/app/NativeActivity", "getPackageName", "()Ljava/lang/String;");
	
	// activity.getPackageName()
	jstring packageName = (*jni)->CallObjectMethod(jni, activity, getPackageName);
	JNI_EXCEPTION_ABORT(jni, "pending exception after activity.getPackageName()");
	
	const char *packageNameUtf = (*jni)->GetStringUTFChars(jni, packageName, NULL);
	
	if (!packageNameUtf) {
		return NULL;
	}
	
	char *packageNameUtfOwned = strdup(packageNameUtf);
	
	(*jni)->ReleaseStringUTFChars(jni, packageName, packageNameUtf);
	
	return packageNameUtfOwned;
#else
	return NULL;
#endif
}

bool KNAccquireMulticastLock(void) {
	/**
	 * Accquire a wifi multicast lock which is needed for sending and reciving
	 * broadcast messages (used by the test client to autodiscover server).
	 * 
	 * SEE: https://lknuth.dev/writings/udp_multicast_on_android/
	 */
	
#ifdef ANDROID
	DO_JNI_STUFF;
	
	jobject activity = gApp->activity->clazz;
	
	// Object getSystemService(String name)
	jmethodID getSystemService = jni_get_method_id(jni, "android/app/NativeActivity", "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;");
	
	// "wifi"
	jstring wifi = (*jni)->NewStringUTF(jni, "wifi");
	
	JNI_EXCEPTION_ABORT(jni, "pending exception after creating 'wifi' string");
	
	// getSystemService("wifi")
	jobject wifiService = (*jni)->CallObjectMethod(jni, activity, getSystemService, wifi);
	
	JNI_EXCEPTION_ABORT(jni, "pending exception after activity.getSystemService('wifi')");
	
	if (!wifiService) { // todo whatever null check actually needs to be done here
		return false;
	}
	
	// Method ID for createMulticastLock
	jmethodID createMulticastLock = jni_get_method_id(jni, "android/net/wifi/WifiManager", "createMulticastLock", "(Ljava/lang/String;)Landroid/net/wifi/WifiManager$MulticastLock;");
	
	// "katielib"
	jstring katielib = (*jni)->NewStringUTF(jni, "KatieLib");
	
	// .createMulticastLock('KatieLib')
	jobject multicastLock = (*jni)->CallObjectMethod(jni, wifiService, createMulticastLock, katielib);
	
	JNI_EXCEPTION_ABORT(jni, "pending exception after wifiService.createMulticastLock('KatieLib')");
	
	// Method ID for WifiManager.MulticastLock#acquire
	jmethodID acquire = jni_get_method_id(jni, "android/net/wifi/WifiManager$MulticastLock", "acquire", "()V");
	
	// .acquire()
	(*jni)->CallVoidMethod(jni, multicastLock, acquire);
	
	JNI_EXCEPTION_ABORT(jni, "pending exception after multicastLock.acquire()");
	
	return true;
#else
	return true;
#endif
}

#define ANDROID_R_ID_CONTENT 0x01020002

void KNCaptureMouse(bool capture) {
#ifdef ANDROID
	DO_JNI_STUFF;
	
	jobject activity = gApp->activity->clazz;
	
	jmethodID findViewById = jni_get_method_id(jni, "android/app/NativeActivity", "findViewById", "(I)Landroid/view/View;");
	
	jobject view = (*jni)->CallObjectMethod(jni, activity, findViewById, ANDROID_R_ID_CONTENT);
	
	JNI_EXCEPTION_ABORT(jni, "activity.findViewById(0x01020002)");
	
#if 1
	jmethodID getRootView = jni_get_method_id(jni, "android/view/View", "getRootView", "()Landroid/view/View;");
	
	view = (*jni)->CallObjectMethod(jni, view, getRootView);
	
	JNI_EXCEPTION_ABORT(jni, "view.getRootView()");
#else
	jmethodID getChildAt = jni_get_method_id(jni, "android/view/ViewGroup", "getChildAt", "(I)Landroid/view/View;");
	
	view = (*jni)->CallObjectMethod(jni, view, getChildAt, 0);
	
	JNI_EXCEPTION_ABORT(jni, "view.getChildAt(0)");
#endif
	
	if (capture) {
		jmethodID requestPointerCapture = jni_get_method_id(jni, "android/view/View", "requestPointerCapture", "()V");
		
		(*jni)->CallVoidMethod(jni, view, requestPointerCapture);
		
		JNI_EXCEPTION_ABORT(jni, "view.requestPointerCapture()");
	}
	else {
		jmethodID releasePointerCapture = jni_get_method_id(jni, "android/view/View", "releasePointerCapture", "()V");
		
		(*jni)->CallVoidMethod(jni, view, releasePointerCapture);
		
		JNI_EXCEPTION_ABORT(jni, "view.releasePointerCapture()");
	}
#endif
}

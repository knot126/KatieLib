/**
 * Provides calling shutdown() on QiScript exit, which is not normally a feature
 * for some reason.
 */

#include <yiploader/yiploader.h>
#include "smashhit.h"
#include "../util.h"

YipDetour gShutdownDetour;

static void (*QiScript_shutdown)(QiScript *this);
static bool (*QiScript_execute)(QiScript *this, QiString *code);

void QiScript_shutdown_hook(QiScript *this) {
	QiString qCode = {.data = "shutdown()", .length = 10};
	QiScript_execute(this, &qCode);
	YipDetourSwap(&gShutdownDetour);
	QiScript_shutdown(this);
	YipDetourSwap(&gShutdownDetour);
}

const char *KNInitShutdown(void) {
	QiScript_execute = YipLookupSymbol("_ZN8QiScript7executeERK8QiString");
	
	if (!QiScript_execute) { return "Cannot find QiScript::execute(QiString)!!"; }
	
	QiScript_shutdown = YipLookupSymbol("_ZN8QiScript8shutdownEv");
	
	if (!YipDetourFunction(&gShutdownDetour, "_ZN8QiScript8shutdownEv", &QiScript_shutdown_hook)) {
		return "Cannot hook QiScript::shutdown()!!";
	}
	
	return NULL;
}

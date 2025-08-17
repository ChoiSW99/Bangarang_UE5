#pragma once

#define IF_NULL_PRINTLOG_RETURN(cond, msg) \
	if (!(cond)) { PRINTLOG_CSW(Error, msg); return; }
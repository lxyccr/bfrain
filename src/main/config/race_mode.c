/*
 * Race Mode - Configuration protection for competition use
 */

#include <stdbool.h>
#include <string.h>

#include "platform.h"

#include "config/race_mode.h"

// Default service mode password - change this for your own build
// This is a simple compile-time password. For production, consider
// using a GPIO-based or stick-combination-based unlock mechanism.
#define RACE_MODE_SERVICE_PASSWORD "bfrace2026"

static raceModeState_e raceModeState = RACE_MODE_ACTIVE;

bool raceModeIsActive(void)
{
    return raceModeState == RACE_MODE_ACTIVE;
}

const char *raceModeGetStateString(void)
{
    return (raceModeState == RACE_MODE_ACTIVE) ? "RACE" : "SERVICE";
}

bool raceModeEnterService(const char *password)
{
    if (strcmp(password, RACE_MODE_SERVICE_PASSWORD) == 0) {
        raceModeState = SERVICE_MODE_ACTIVE;
        return true;
    }
    return false;
}

void raceModeEnterRace(void)
{
    raceModeState = RACE_MODE_ACTIVE;
}

void raceModeInit(void)
{
    // Always start in Race Mode at boot for maximum protection
    raceModeState = RACE_MODE_ACTIVE;
}
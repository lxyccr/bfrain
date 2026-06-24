/*
 * Race Mode - Configuration protection for competition use
 *
 * When Race Mode is active:
 *   - Config reads (dump/diff/get) are blocked
 *   - Config writes (set/save/defaults) are blocked
 *   - Flight runtime continues to use real config values
 *
 * Service Mode restores full config access.
 */

#pragma once

#include <stdbool.h>

typedef enum {
    RACE_MODE_ACTIVE,    // Locked: config read/write blocked
    SERVICE_MODE_ACTIVE  // Unlocked: full access
} raceModeState_e;

// Check if Race Mode is currently active (config access blocked)
bool raceModeIsActive(void);

// Get current mode as string for status display
const char *raceModeGetStateString(void);

// Enter Service Mode (full config access) with password verification
// Returns true if password is correct and mode changed
bool raceModeEnterService(const char *password);

// Exit Service Mode, return to Race Mode
void raceModeEnterRace(void);

// Initialize race mode state at boot
void raceModeInit(void);
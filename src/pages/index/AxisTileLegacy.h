// -----------------------------------------------------------------------------------
// OnStep 4.24 axis configuration tile
#pragma once

#include "../htmlHeaders.h"
#include "../htmlMessages.h"
#include "../htmlScripts.h"

struct LegacyAxisSettings {
  double stepsPerMeasure;
  int16_t min, max, microsteps, currentRun;
  int8_t reverse;
};
bool decodeAxisSettings(char*, LegacyAxisSettings*);
bool validateAxisSettings(int, bool, LegacyAxisSettings);
extern bool axisTile(int axis, String &data);
extern void axisTileAjax(int axis, String &data);
extern void axisTileGet();

const char html_indexDriverStatus[] PROGMEM = L_DRIVER " " L_STATUS ": <span id='dvr_stat%d' class='c'>%s</span><br />";

#if DRIVE_CONFIGURATION == ON
  const char html_configAxisSpd[] PROGMEM =
  " <input style='width: 7em;' value='%s' type='number' name='a%dspm' min='%d' max='%ld' step='any'>&nbsp; " L_ADV_SET_SPD "<br />\n";
  const char html_configAxisSpu[] PROGMEM =
  " <input style='width: 7em;' value='%s' type='number' name='a%dspm' min='0.01' max='10' step='any'>&nbsp; " L_ADV_SET_SPM "<br />\n";
  const char html_configAxisMicroSteps[] PROGMEM =
  " <input style='width: 7em;' value='%d' type='number' name='a%dustp' min='1' max='256' step='1'>&nbsp; " L_ADV_SET_TRAK_us "<br />\n";
  const char html_configAxisCurrentTrak[] PROGMEM =
  " <input style='width: 7em;' value='%d' type='number' name='a%dI' min='-1' max='%d' step='1'>&nbsp; " L_ADV_SET_TRAK_ma "<br />\n";
  const char html_configAxisReverse[] PROGMEM =
  " <input style='width: 7em;' value='%d' type='number' name='a%drev' min='0' max='1' step='1'>&nbsp; " L_ADV_SET_REV "<br />\n";
  const char html_configAxisMin[] PROGMEM =
  " <input style='width: 7em;' value='%d' type='number' name='a%dmin' min='%d' max='%d' step='1'>&nbsp;%s&nbsp; " L_ADV_SET_MIN "<br />\n";
  const char html_configAxisMax[] PROGMEM =
  " <input style='width: 7em;' value='%d' type='number' name='a%dmax' min='%d' max='%d' step='1'>&nbsp;%s&nbsp; " L_ADV_SET_MAX "<br /><br />\n";
  const char html_configAxisRevert[] PROGMEM =
  "<button name='revert' value='%d' type='submit'>" L_REVERT "</button>";
#endif

// -----------------------------------------------------------------------------------
// Controller Status tile
#pragma once

#include "../htmlHeaders.h"
#include "../htmlMessages.h"
#include "../htmlScripts.h"

extern void statusTile(String &data);
extern void statusTileAjax(String &data);
extern void statusTileGet();

const char html_indexGeneralError[] PROGMEM = L_LAST_GENERAL_ERROR ": <span id='last_err' class='c'>%s</span><br />\n";

const char html_indexWorkload[] PROGMEM = L_WORKLOAD ": <span id='work_load' class='c'>%s</span><br />\n";

#if DISPLAY_INTERNAL_TEMPERATURE == ON
  const char html_indexTemp[] PROGMEM = "%s <span id='tphd_%c' class='c'>%s</span><br />";
#endif

#if OPERATIONAL_MODE == WIFI
  const char html_indexSignalStrength[] PROGMEM = L_WIRELESS_SIGNAL_STRENGTH ": <span id='signal' class='c'>%s</span><br />\n";
#endif

const char html_indexMountType[] PROGMEM =
  L_PAGE_MOUNT L_ADV_MOUNT_TYPE "<br /><select style='width: 7em;' name='mountt'>"
  "<option value='1'%s>GEM</option>"
  "<option value='2'%s>EQ Fork</option>"
  "<option value='3'%s>Alt/Azm</option>"
  #if DISPLAY_TRACKER_OPTION == ON
    "<option value='5'%s>Tracker</option>"
  #endif
  "</select><br /><br />\n";

const char html_resetNotes[] PROGMEM =
  "Notes:<ul>"
  "<li>" L_RESET_MSG1 "</li>"
  "<li>" L_DOWN_MESSAGE1 "</li>"
  "</ul>\n";

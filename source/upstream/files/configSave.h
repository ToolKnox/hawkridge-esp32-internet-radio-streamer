// Hawkridge change (2026-12-14): the config portal password was the literal "password" (lines 220 and 231 of the
// original file). It is now CONFIG_AP_PASSWORD below: set your own, 8 to 63 characters, before uploading.
// Original file: SIMPLE ESP32 Radio Streamer by hausofpayne17 (Gord Payne), CC BY-NC-SA 4.0
// https://www.instructables.com/SIMPLE-ESP32-Radio-Streamer/  licence: https://creativecommons.org/licenses/by-nc-sa/4.0/
#define CONFIG_AP_PASSWORD "CHANGE-ME-8-chars"

// loading and saving of prefs to/from SPIFFS


void configModeCallback(WiFiManager *myWiFiManager)
// Called when config mode launched
{
  Serial.println("Entered Configuration Mode");

  //Serial.print("Config SSID: ");
  //Serial.println(myWiFiManager->getConfigPortalSSID());

  //Serial.print("Config IP Address: ");
  //Serial.println(WiFi.softAPIP());
}

void saveConfigFile() {
  // Save Config in JSON format

  Serial.println(F("Saving configuration..."));

  // Create a JSON document
  StaticJsonDocument<jsonFileSize> json;
  json["ssidjs"] = ssid; // standard connection ssid
  json["pswdjs"] = password; // standard connection password
  json["hsSSIDjs"] = hsSSID;// not used here
  json["hsPSWDjs"] = hsPSWD;// not used here
   json["stn1IDjs"] = stations[0];
  json["stn1urljs"] = radiopresets[0];
  json["stn2IDjs"] = stations[1];
  json["stn2urljs"] = radiopresets[1];
  json["stn3IDjs"] = stations[2];
  json["stn3urljs"] = radiopresets[2];
  json["stn4IDjs"] = stations[3];
  json["stn4urljs"] = radiopresets[3];
  json["stn5IDjs"] = stations[4];
  json["stn5urljs"] = radiopresets[4];
  json["stn6IDjs"] = stations[5];
  json["stn6urljs"] = radiopresets[5];
  json["stn7IDjs"] = stations[6];
  json["stn7urljs"] = radiopresets[6];
  json["stn8IDjs"] = stations[7];
  json["stn8urljs"] = radiopresets[7];
  json["stn9IDjs"] = stations[8];
  json["stn9urljs"] =radiopresets[8];
  json["stn10IDjs"] = stations[9];
  json["stn10urljs"] = radiopresets[9];

  // Open config file
  SPIFFS.begin(true);
  File configFile = SPIFFS.open(JSON_CONFIG_FILE, "w");
  if (!configFile)
  {
    // Error, file did not open
    Serial.println("failed to open config file for writing");
  }

  // Serialize JSON data to write to file
  serializeJsonPretty(json, Serial);
  if (serializeJson(json, configFile) == 0)
  {
    // Error writing file
    Serial.println(F("Failed to write to file"));
  } else {
    Serial.println("*** FILE WRITTEN ***");
  }
  // Close file
  configFile.close();
}

bool loadConfigFile() {
  // Load existing configuration file

  // Uncomment if we need to format filesystem
  //SPIFFS.format();

  // Read configuration from FS json
  Serial.println("Mounting File System...");

  // May need to make it begin(true) first time you are using SPIFFS
  if (SPIFFS.begin(false) || SPIFFS.begin(true))
  {
    Serial.println("mounted file system");
    if (SPIFFS.exists(JSON_CONFIG_FILE))
    {
      // The file exists, reading and loading
      Serial.println("reading config file");
      File configFile = SPIFFS.open(JSON_CONFIG_FILE, "r");
      if (configFile)
      {
        Serial.println("Opened configuration file");
        StaticJsonDocument<jsonFileSize> json;
        DeserializationError error = deserializeJson(json, configFile);
        serializeJsonPretty(json, Serial);
        if (!error)
        {
          Serial.println("Parsing JSON");
          strcpy(ssid, json["ssidjs"]);
          strcpy(password, json["pswdjs"]);
          strcpy(hsSSID, json["hsSSIDjs"]);
          strcpy(hsPSWD, json["hsPSWDjs"]);
         Serial.print("read ssid: ");
         Serial.println(hsSSID);
         Serial.print("read pswd: ");
         Serial.println(hsPSWD);

          strcpy(stations[0], json["stn1IDjs"]);
          strcpy(radiopresets[0], json["stn1urljs"]);
          strcpy(stations[1], json["stn2IDjs"]);
          strcpy(radiopresets[1], json["stn2urljs"]);
          strcpy(stations[2], json["stn3IDjs"]);
          strcpy(radiopresets[2], json["stn3urljs"]);
          strcpy(stations[3], json["stn4IDjs"]);
          strcpy(radiopresets[3], json["stn4urljs"]);
          strcpy(stations[4], json["stn5IDjs"]);
          strcpy(radiopresets[4], json["stn5urljs"]);
          strcpy(stations[5], json["stn6IDjs"]);
          strcpy(radiopresets[5], json["stn6urljs"]);
          strcpy(stations[6], json["stn7IDjs"]);
          strcpy(radiopresets[6], json["stn7urljs"]);
          strcpy(stations[7], json["stn8IDjs"]);
          strcpy(radiopresets[7], json["stn8urljs"]);
          strcpy(stations[8], json["stn9IDjs"]);
          strcpy(radiopresets[8], json["stn9urljs"]);
          strcpy(stations[9], json["stn10IDjs"]);
          strcpy(radiopresets[9], json["stn10urljs"]);

          
          return true;
        }
      } else {
        // Error loading JSON data
        Serial.println("Failed to load json config");
      }

    } else {
      // Error mounting file system
      Serial.println("Failed to mount FS");
    }
  }
  return false;
}


void setupNetworkAndFile() { // Change to true when testing to force configuration every time we run
 // Define WiFiManager Object
WiFiManager wm;
bool forceConfig = false;

  bool spiffsSetup = loadConfigFile();
  if (!spiffsSetup)
  {
    Serial.println(F("Forcing config mode as there is no saved config"));
    forceConfig = true;
  }

  // Explicitly set WiFi mode
  WiFi.mode(WIFI_STA);

  // Setup Serial monitor


  // Reset settings (only for development)
  wm.resetSettings();

  // Set config save notify callback - not needed as intentionally called
  //wm.setSaveConfigCallback(saveConfigCallback);

  // Set callback that gets called when connecting to previous WiFi fails, and enters Access Point mode
  wm.setAPCallback(configModeCallback);

  // Custom elements

  // Text box (String) - 50 characters maximum
   
  WiFiManagerParameter stn1IDbx("stn1el", "Station 1 ID (numbers and / or LED letters):", stations[0], 4);
  WiFiManagerParameter stn1urlbx("stn1uel", "Station 1 URL:", radiopresets[0], 90);
  WiFiManagerParameter stn2IDbx("stn2el", "Station 2 ID:", stations[1], 4);
  WiFiManagerParameter stn2urlbx("stn2uel", "Station 2 URL:", radiopresets[1], 90);
  WiFiManagerParameter stn3IDbx("stn3el", "Station 3 ID:", stations[2], 4);
  WiFiManagerParameter stn3urlbx("stn3uel", "Station 3 URL:", radiopresets[2] , 90);
  WiFiManagerParameter stn4IDbx("stn4el", "Station 4 ID:", stations[3], 4);
  WiFiManagerParameter stn4urlbx("stn4uel", "Station 4 URL:", radiopresets[3], 90);
  WiFiManagerParameter stn5IDbx("stn5el", "Station 5 ID:", stations[4], 4);
  WiFiManagerParameter stn5urlbx("stn5uel", "Station 5 URL:", radiopresets[4], 90);
  WiFiManagerParameter stn6IDbx("stn6el", "Station 6 ID:", stations[5], 4);
  WiFiManagerParameter stn6urlbx("stn6uel", "Station 6 URL:", radiopresets[5], 90);
  WiFiManagerParameter stn7IDbx("stn7el", "Station 7 ID:", stations[6], 4);
  WiFiManagerParameter stn7urlbx("stn7uel", "Station 7 URL:", radiopresets[6], 90);
  WiFiManagerParameter stn8IDbx("stn8el", "Station 8 ID:", stations[7], 4);
  WiFiManagerParameter stn8urlbx("stn8uel", "Station 8 URL:", radiopresets[7], 90);
  WiFiManagerParameter stn9IDbx("stn9el", "Station 9 ID:", stations[8], 4);
  WiFiManagerParameter stn9urlbx("stn9uel", "Station 9 URL:", radiopresets[8], 90);
  WiFiManagerParameter stn10IDbx("stn10el", "Station 10 ID:", stations[9], 4);
  WiFiManagerParameter stn10urlbx("stn10uel", "Station 10 URL:", radiopresets[9], 90);

  // Add all defined parameters
  wm.addParameter(&stn1IDbx);
  wm.addParameter(&stn1urlbx);
  wm.addParameter(&stn2IDbx);
  wm.addParameter(&stn2urlbx);
  wm.addParameter(&stn3IDbx);
  wm.addParameter(&stn3urlbx);
  wm.addParameter(&stn4IDbx);
  wm.addParameter(&stn4urlbx);
  wm.addParameter(&stn5IDbx);
  wm.addParameter(&stn5urlbx);
  wm.addParameter(&stn6IDbx);
  wm.addParameter(&stn6urlbx);
  wm.addParameter(&stn7IDbx);
  wm.addParameter(&stn7urlbx);
  wm.addParameter(&stn8IDbx);
  wm.addParameter(&stn8urlbx);
  wm.addParameter(&stn9IDbx);
  wm.addParameter(&stn9urlbx);
  wm.addParameter(&stn10IDbx);
  wm.addParameter(&stn10urlbx);
  if (forceConfig)
    // Run if we need a configuration
  {
    if (!wm.startConfigPortal("RadioAP", CONFIG_AP_PASSWORD))
    {
      Serial.println("failed to connect and hit timeout");
      delay(3000);
      //reset and try again, or maybe put it to deep sleep
      ESP.restart();
      delay(5000);
    }
  }
  else
  {
    if (!wm.autoConnect("RadioAP", CONFIG_AP_PASSWORD))
    {
      Serial.println("failed to connect and hit timeout");
      delay(3000);
      // if we still have not connected restart and try all over again
      ESP.restart();
      delay(5000);
    }
  }

  // If we get here, we are connected to the WiFi

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Lets deal with the user config values

  // Copy the string value
  strncpy(ssid, String(WiFi.SSID()).c_str(), sizeof(ssid));
  strncpy(password, String(WiFi.psk()).c_str(), sizeof(password)) ;
 // strncpy(hsSSID, hsSSIDbx.getValue(), sizeof(hsSSID));
 // strncpy(hsPSWD, hsPSWDbx.getValue(), sizeof(hsPSWD));
  strncpy(stations[0], stn1IDbx.getValue(), sizeof(stations[0]) - 1);
 // Serial.print("Station 0 ID: ");
 // Serial.println(stations[0]);
  strncpy(radiopresets[0], stn1urlbx.getValue(), sizeof(radiopresets[0]) - 1);
 // Serial.print("Station 0 URL: ");
 // Serial.println(radiopresets[0]);
  strncpy(stations[1], stn2IDbx.getValue(), sizeof(stations[1]) - 1);
 // Serial.print("Station 1 ID: ^");
 // Serial.print(stations[1]);
 // Serial.println("^");
  strncpy(radiopresets[1], stn2urlbx.getValue(), sizeof(radiopresets[1]) - 1);
  //Serial.print("Station 1 URL: ^");
 // Serial.print(radiopresets[1]);
 // Serial.println("^");
  strncpy(stations[2], stn3IDbx.getValue(), sizeof(stations[2]) - 1);
 // Serial.print("Station 2 ID: ^");
 // Serial.print(stations[2]);
 // Serial.println("^");
  strncpy(radiopresets[2], stn3urlbx.getValue(), sizeof(radiopresets[2]) - 1);
 // Serial.print("Station 2 URL: ^");
//  Serial.println(radiopresets[2]);
  strncpy(stations[3], stn4IDbx.getValue(), sizeof(stations[3]) - 1);
  //Serial.print("Station 3 ID: ^");
  //Serial.print(stations[3]);
 // Serial.println("^");
  strncpy(radiopresets[3], stn4urlbx.getValue(), sizeof(radiopresets[3]) - 1);
 // Serial.print("Station 3 URL: ^");
 // Serial.print(radiopresets[3]);
 // Serial.println("^");
  strncpy(stations[4], stn5IDbx.getValue(), sizeof(stations[4]) - 1);
  //Serial.print("Station 4 ID: ^");
  //Serial.print(stations[4]);
  //Serial.println("^");
  strncpy(radiopresets[4], stn5urlbx.getValue(), sizeof(radiopresets[4]) - 1);
  //Serial.print("Station 4 URL: ");
  //Serial.println(radiopresets[4]);
  strncpy(stations[5], stn6IDbx.getValue(), sizeof(stations[5]) - 1);
  //Serial.print("Station 5 ID: ^");
  //Serial.print(stations[5]);
  //Serial.println("^");
  strncpy(radiopresets[5], stn6urlbx.getValue(), sizeof(radiopresets[5]) - 1);
  //Serial.print("Station 5 URL: ^");
  //Serial.print(radiopresets[5]);
  //Serial.println("^");
  strncpy(stations[6], stn7IDbx.getValue(), sizeof(stations[6]) - 1);
  //Serial.print("Station 6 ID: ^");
  //Serial.print(stations[6]);
  //Serial.println("^");
  strncpy(radiopresets[6], stn7urlbx.getValue(), sizeof(radiopresets[6]) - 1);
  //Serial.print("Station 6 URL: ^");
  //Serial.print(radiopresets[6]);
  //Serial.println("^");
  strncpy(stations[7], stn8IDbx.getValue(), sizeof(stations[7]) - 1);
  //Serial.print("Station 7 ID: ^");
  //Serial.print(stations[7]);
  //Serial.println("^");
  strncpy(radiopresets[7], stn8urlbx.getValue(), sizeof(radiopresets[7]) - 1);
  //Serial.print("Station 7 URL: ^");
  //Serial.print(radiopresets[7]);
  //Serial.println("^");
  strncpy(stations[8], stn9IDbx.getValue(), sizeof(stations[8]) - 1);
  //Serial.print("Station 8 ID: ^");
  //Serial.print(stations[8]);
  //Serial.println("^");
  strncpy(radiopresets[8], stn9urlbx.getValue(), sizeof(radiopresets[8]) - 1);
  //Serial.print("Station 8 URL: ^");
  //Serial.print(radiopresets[8]);
  //Serial.println("^");
  strncpy(stations[9], stn10IDbx.getValue(), sizeof(stations[9]) - 1);
  //Serial.print("Station 9 ID: ^");
  //Serial.print(stations[0]);
  //Serial.println("^");
  strncpy(radiopresets[9], stn10urlbx.getValue(), sizeof(radiopresets[9]) - 1);
  //Serial.print("Station 9 URL: ^");
  //Serial.print(radiopresets[9]);
  //Serial.println("^");
  saveConfigFile(); // resave with latest values
}

void createConfigFile() {
  // create Config file since none exists, in JSON format
  Serial.println(F("Saving configuration..."));
  // Create a JSON document
  StaticJsonDocument<jsonFileSize> json;
  json["ssidjs"] = "ssid"; // standard connection ssid
  json["pswdjs"] = "password"; // standard connection password
  json["hsSSIDjs"] = "hsSSID";
  json["hsPSWDjs"] = "hsPSWD";
   json["stn1IDjs"] = "stnID";
  json["stn1urljs"] = "url";
  json["stn2IDjs"] = "stnID";
  json["stn2urljs"] = "url";
  json["stn3IDjs"] = "stnID";
  json["stn3urljs"] = "url";
  json["stn4IDjs"] = "stnID";
  json["stn4urljs"] = "url";
  json["stn5IDjs"] = "stnID";
  json["stn5urljs"] = "url";
  json["stn6IDjs"] = "stnID";
  json["stn6urljs"] = "url";
  json["stn7IDjs"] = "stnID";
  json["stn7urljs"] = "url";
  json["stn8IDjs"] = "stnID";
  json["stn8urljs"] = "url";
  json["stn9IDjs"] = "stnID";
  json["stn9urljs"] ="url";
  json["stn10IDjs"] = "stnID";
  json["stn10urljs"] = "url";

  // Open config file
  SPIFFS.begin(true);
  File configFile = SPIFFS.open(JSON_CONFIG_FILE, "w");
  if (!configFile)
  {
    // Error, file did not open
    Serial.println("failed to open config file for writing");
  }

  // Serialize JSON data to write to file
  serializeJsonPretty(json, Serial);
  if (serializeJson(json, configFile) == 0)
  {
    // Error writing file
    Serial.println(F("Failed to write to file"));
  } else {
    Serial.println("*** FILE WRITTEN ***");
  }
  // Close file
  configFile.close();
}

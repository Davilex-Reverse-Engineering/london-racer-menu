#ifndef SAVE_HANDLER_HPP
#define SAVE_HANDLER_HPP

#include "../vendor/SDL/include/SDL3/SDL.h"

#include <string>
#include <stdint.h>

#include "constants.hpp"
#include "IniHandler.hpp"

class SaveHandler {
public:
  SaveHandler();
  ~SaveHandler();

  bool load();
  bool write();
  bool create(const std::string &player_name);

private:
  const std::string file_name = "Current.rcr";
  const std::string player_name = "Player";

  IniHandler * game_ini_handler = NULL;
  IniHandler * raser_ini_handler = NULL;

  typedef struct OwnedCar {
    uint32_t damage_percentage;
    bool engine_upgraded;
    bool tires_upgraded;
    bool nitrous_upgraded;
    bool brakes_upgraded;
    bool gearbox_upgraded;
    uint8_t league;
    uint8_t car_id;
  } OwnedCar;

  typedef struct Settings {
    uint32_t resolution_id;
    uint32_t sound_fx_volume;
    uint32_t music_volume;
    uint32_t police_volume;
    bool sound_fx_enabled;
    bool music_enabled;
    uint8_t mystery_value1;
    uint8_t mystery_value2;
    bool info_screen_enabled;
    uint8_t mystery_value3;
    bool police_sound_enabled;
    uint32_t keycode_accelerate;
    uint32_t keycode_brake;
    uint32_t keycode_left;
    uint32_t keycode_right;
    uint32_t keycode_boost;
    uint32_t keycode_handbrake;
    uint32_t keycode_horn;
    uint32_t input_method;
    uint32_t steering_sensitivity;
  } Settings;

  typedef struct RaceRecordEntry {
    bool is_player;
    uint32_t position;
    uint32_t time;
    uint8_t league;
    uint8_t car;
    std::string name;  // 32 bytes long in the file
  } RaceRecordEntry;

  typedef struct RaceRecords {
    uint32_t racer_count;
    RaceRecordEntry * records;
    uint32_t lap_count;
    uint32_t * player_lap_times;
  } RaceRecords;

  typedef struct LeaguePointsEntry {
    uint32_t points;
    bool is_player;
    uint32_t league;
    uint32_t last_finish_position;
  } LeaguePointsEntry;

  typedef struct LeagueData {
    uint8_t unknown0[10];
    uint32_t record_count;
    RaceRecords * race_records;
    uint8_t racer_count;
    uint8_t unknown1;
    uint8_t unknown2;
    uint8_t unknown3;
    LeaguePointsEntry * league_points_entries;  // Count is equal to the amount of racers
    uint32_t unknown4;
    uint32_t league_after;
    uint32_t track_total_count;
  } LeagueData;

  typedef struct SaveData {
    std::string name;  // Takes up 32 bytes in the file
    uint32_t money;
    SDL_DateTime timestamp;
    uint32_t selected_car;
    uint32_t owned_car_count;
    OwnedCar * owned_cars;
    Settings settings;
    uint32_t current_league;  // Can be 0, 1 or 2
    bool all_leagues_completed;  // This is wrong, it is true when all leagues have been completed or when a save is new
    bool league1_unlocked;
    bool league2_unlocked;
    bool league_introduction_watched;
    uint32_t league_to_show_introduction_for;  // Only used if league_introduction_watched is false
    uint8_t unknown1[3];  // This seems to always be filled with 0s
    uint8_t races_completed_in_current_league;
    uint8_t unknown2[3];
    LeagueData league0;
    LeagueData league1;
    LeagueData league2;
    uint8_t unknown3[16];
    uint32_t unknown4;
    uint32_t unknown5;
    uint8_t league0_car_unlocked[CAR_COUNT];
    uint8_t league1_car_unlocked[CAR_COUNT];
    uint8_t league2_car_unlocked[CAR_COUNT];
    uint32_t track_count;
    bool * track_unlocked;
    uint32_t * best_finish_position;
    bool * time_trial_beaten;
    RaceRecords last_race_records;
  } SaveData;

  SaveData save_data;
  bool loaded = false;

  void unload();

  bool readSaveData(SDL_IOStream * stream);
  bool writeSaveData(SDL_IOStream * stream);

  bool writeGameIni();
  bool writeRaserIni();

  bool readOwnedCars(SDL_IOStream * stream);
  bool writeOwnedCars(SDL_IOStream * stream);
  bool readSettings(SDL_IOStream * stream);
  bool writeSettings(SDL_IOStream * stream);
  bool readRaceRecordEntry(SDL_IOStream * stream, RaceRecordEntry * race_record_entry);
  bool writeRaceRecordEntry(SDL_IOStream * stream, RaceRecordEntry * race_record_entry);
  bool readRaceRecords(SDL_IOStream * stream, RaceRecords * race_records);
  bool writeRaceRecords(SDL_IOStream * stream, RaceRecords * race_records);
  bool readLeaguePointsEntry(SDL_IOStream * stream, LeaguePointsEntry * league_points_entry);
  bool writeLeaguePointsEntry(SDL_IOStream * stream, LeaguePointsEntry * league_points_entry);
  bool readLeagueData(SDL_IOStream * stream, LeagueData * league_data);
  bool writeLeagueData(SDL_IOStream * stream, LeagueData * league_data);
  
  bool readFileSignature(SDL_IOStream * stream);
  bool writeFileSignature(SDL_IOStream * stream);
  bool readName(SDL_IOStream * stream, std::string * output_string);
  bool writeName(SDL_IOStream * stream, std::string &input_string);
  bool readTimestamp(SDL_IOStream * stream);
  bool writeTimestamp(SDL_IOStream * stream);

  void updateTimestamp();

};

#endif // SAVE_HANDLER_HPP
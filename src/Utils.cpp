#include "Utils.hpp"

#include "../vendor/SDL/include/SDL3/SDL.h"

#include <filesystem>

std::string Utils::getFullPath(const std::string &file_name) {
  std::filesystem::path file_path = file_name;
  if (file_path.is_absolute()) {
    return file_path.generic_string();
  }

  std::filesystem::path working_directory; 
  const char * sdl_base_directory = SDL_GetBasePath();
  if (sdl_base_directory) {
    working_directory = std::filesystem::path(sdl_base_directory);
  } else {
    working_directory = std::filesystem::path(".");
  }

  if (std::filesystem::exists(working_directory / file_path)) {
    return (working_directory / file_path).generic_string();
  }

  std::string current_file_name = "";
  std::filesystem::directory_iterator current_directory_files(working_directory);
  for (auto &file : current_directory_files) {
    if (file.is_directory()) {
      continue;
    }
    current_file_name = file.path().filename().generic_string();

    bool files_match = true;
    for (size_t i = 0; i < file_name.length(); i++) {
      if (std::tolower(file_name[i]) != std::tolower(current_file_name[i])) {
        files_match = false;
        break;
      }
    }
    if (files_match) {
      return (working_directory / current_file_name).generic_string();
    }
  }

  SDL_Log("Could not find file %s", file_name.c_str());
  return file_name;
}

std::string Utils::Windows1252ToString(void * windows_1252_string, size_t length)
{
  SDL_iconv_t iconv = SDL_iconv_open("UTF-8", "ISO-8859-1");
  if ((size_t)iconv == SDL_ICONV_ERROR) {
    SDL_Log("Failed to start iconv, ISO-8859-1 support might not be loadable");
    return "";
  }
  void * original = windows_1252_string;
  size_t inbytesleft = length;
  size_t outbytesleft = length * 3;
  char * target = (char *) SDL_calloc(length, 3);  // 3 is probably overkill tbh
  char * target_start = target;

  size_t iconv_result = SDL_iconv(iconv, (const char **)&original, &inbytesleft, &target, &outbytesleft);
  if (iconv_result <= length * 3) {
    std::string result = std::string((char *)target_start, length);
    free(target_start);
    SDL_iconv_close(iconv);
    return result;
  }

  SDL_Log("Failed convert with status %u (%i)", iconv_result, iconv_result);
  free(target_start);
  SDL_iconv_close(iconv);
  return "";
}

// Make sure reserved bytes are set to 0
bool Utils::validatedReservedBytes(SDL_IOStream *stream, size_t count)
{
  uint8_t reserved_byte = 0;
  for(size_t i = 0; i < count; i++) {
    if(!SDL_ReadU8(stream, &reserved_byte)) {
      SDL_Log("Could not process reserved byte");
      return false;
    }
    if(reserved_byte != 0) {
      SDL_Log("Reserved byte was set to %u instead of 0", reserved_byte);
      return false;
    }
  }
  return true;
}

bool Utils::writeReservedBytes(SDL_IOStream *stream, size_t count)
{
  for(size_t i = 0; i < count; i++) {
    if(!SDL_WriteU8(stream, 0)) {
      SDL_Log("Failed to write reserved byte");
      return false;
    }
  }
  return true;
}

void * Utils::stringToWindows1252(std::string &input_string, uint8_t *output_length)
{
  SDL_iconv_t iconv = SDL_iconv_open("ISO-8859-1", "UTF-8");
  if ((size_t)iconv == SDL_ICONV_ERROR) {
    SDL_Log("Failed to start iconv, ISO-8859-1 support might not be loadable");
    return NULL;
  }

  const char * original = input_string.c_str();
  size_t inbytesleft = input_string.length();
  size_t outbytesleft = 32; // Names are always 32 bytes in total
  void * target = SDL_calloc(outbytesleft, 1);
  void * target_start = target;

  size_t iconv_result = SDL_iconv(iconv, &original, &inbytesleft, (char **)&target, &outbytesleft);
  if (iconv_result <= 32) {
    if (output_length) {
      *output_length = 32 - outbytesleft;
    }
    SDL_iconv_close(iconv);
    return target_start;
  }

  SDL_Log("Failed convert with status %u (%i)", iconv_result, iconv_result);
  SDL_iconv_close(iconv);
  free(target_start);
  return NULL;
}


bool Utils::readLeagueIdU32(SDL_IOStream *stream, uint32_t *league_id)
{
  if(!SDL_ReadU32LE(stream, league_id)) {
    SDL_Log("Failed to read league id");
    return false;
  }
  if(*league_id != 0 && *league_id != 1 && *league_id != 2) {
    SDL_Log("%u is not a valid league id", *league_id);
    return false;
  }
  return true;
}

bool Utils::readLeagueIdU8(SDL_IOStream *stream, uint8_t *league_id)
{
  if(!SDL_ReadU8(stream, league_id)) {
    SDL_Log("Failed to read league id");
    return false;
  }
  if(*league_id != 0 && *league_id != 1 && *league_id != 2) {
    SDL_Log("%u is not a valid league id", *league_id);
    return false;
  }
  return true;
}

bool Utils::readBoolean(SDL_IOStream *stream, bool *boolean)
{
  uint8_t cache = 0;
  if(!SDL_ReadU8(stream, &cache)) {
    SDL_Log("Failed to get boolean");
    return false;
  }
  if(cache > 1) {
    SDL_Log("%u is not a value a boolean should have", cache);
    return false;
  }

  *boolean = (cache == 1);
  return true;
}

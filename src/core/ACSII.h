#pragma once
#include <string_view>

class ACSII {
    public:
      static constexpr std::string_view WELCOME_BANNER = R"(
       _____                     _                _    _    _      
      |_   _|_ _ _ __ ___   __ _| | ___ __   ___ | | _| | _(_) ___ 
        | |/ _` | '_ ` _ \ / _` | |/ / '_ \ / _ \| |/ / |/ / |/ _ \
        | | (_| | | | | | | (_| |   <| | | | (_) |   <|   <| |  __/
        |_|\__,_|_| |_| |_|\__,_|_|\_\_| |_|\___/|_|\_\_|\_\_|\___|
        
                  Welcome to the Tamaknokkie CLI!
      )";

      static constexpr std::string_view DEV_STATUS = R"(
        +----------------------------------------------------------+
        |  [!] DEV BUILD: WORK IN PROGRESS                         |
        |  Notice: Nothing is functional yet. Check back later!    |
        +----------------------------------------------------------+
      )";
};
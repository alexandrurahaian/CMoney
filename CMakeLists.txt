 cmake_minimum_required(VERSION 4.3)

 project(CMoney)


 set(CMAKE_CXX_STANDARD 20)


 include(FetchContent)

 FetchContent_Declare(

         cpr

         URL https://github.com/libcpr/cpr/archive/refs/tags/1.14.2.zip

 )

 FetchContent_Declare(

         json

         URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz

 )


 set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

 set(CPR_BUILD_TESTS OFF CACHE BOOL "" FORCE)

 set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)


 set(ENABLE_ZLIB OFF CACHE BOOL "" FORCE)

 set(CURL_ZLIB OFF CACHE BOOL "" FORCE)


 FetchContent_MakeAvailable(cpr json)


 add_executable(CMoney main.cpp

         Headers/Commands.h

         Sources/Commands.cpp

         Classes/AccountCommand.h

         Classes/Account.cpp

         Classes/Account.h

         Classes/CommandRegistry.cpp

         Classes/CommandRegistry.h

         Headers/Utility.h

         Sources/Utility.cpp

         Headers/Configuration.h

         Sources/Configuration.cpp

         Headers/Enums.h

         Headers/Configs.h

         Classes/CurrencyHandler.cpp

         Classes/CurrencyHandler.h

         Classes/CurrencyHandler.h

         Classes/DateObject.h

         Classes/DateObject.cpp

         Classes/Duration.cpp

         Classes/Duration.h

         Classes/Transaction.h

         Classes/Money.h

         Classes/Command.h

         Headers/Obfuscate.h

         Headers/Obfuscate.h

         Headers/Rates.h

         Headers/Rates.h

         Sources/Rates.cpp

         Sources/Rates.cpp

 )


 target_link_libraries(CMoney PRIVATE

         cpr::cpr

         nlohmann_json

 )

 file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/Configs"

         DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

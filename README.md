This is worlds (maps) editor for my space game [mospace](https://git.sr.ht/~modevstudio/mospace).\
It can be used for adding entities, edit their components & tags, and set some general world properties.\
\
![Screenshot](pics\screen.png)\
\
For installing/cloning this project you should also clone [mospace](https://git.sr.ht/~modevstudio/mospace) project beside it.\
Editor uses assets and database files from this game.\
You don't have to compile the editor to run it, all the necessary release files (for windows) are located in the folder **bin**.\
I am using [MSYS2](https://www.msys2.org/) for managing libraries that I use for development in C.\
\
**Dependencies**:\
- [raylib](https://packages.msys2.org/base/mingw-w64-raylib): for graphics and user events;
- [flecs](https://packages.msys2.org/base/mingw-w64-flecs): fast entity component system;
- [sqlite](https://packages.msys2.org/base/mingw-w64-sqlite3): for reading/writing to database;
- [json-c](https://packages.msys2.org/base/mingw-w64-json-c): for reading/writting settings;
- [hashmap](https://github.com/tidwall/hashmap.c.git): hash map implementation in C;
- [string](https://github.com/tezc/sc/tree/master/string): for easy string manipulation;
\
It has four tool windows inside:\
\

This is worlds (maps) editor for my space game [mospace](https://git.sr.ht/~modevstudio/mospace). It can be used for adding entities, edit their components & tags, and set some general world properties.\
\
![Screenshot](pics\screen.png)\
\
For installing/cloning this project you should also clone [mospace](https://git.sr.ht/~modevstudio/mospace) project beside it. Editor uses assets and database files from this game. You don't have to compile the editor to run it, all the necessary release files (for windows) are located in the folder **bin**.\
\
I am using [MSYS2](https://www.msys2.org/) for managing libraries that I use for development in C.\
\
**Dependencies**:\
\
~ [raylib](https://packages.msys2.org/base/mingw-w64-raylib): for graphics and user events;\
~ [raygui](https://github.com/raysan5/raygui): for immediate-mode gui;\
~ [flecs](https://packages.msys2.org/base/mingw-w64-flecs): fast entity component system;\
~ [sqlite](https://packages.msys2.org/base/mingw-w64-sqlite3): for reading/writing to database;\
~ [json-c](https://packages.msys2.org/base/mingw-w64-json-c): for reading/writing settings;\
~ [hashmap](https://github.com/tidwall/hashmap.c.git): hash map implementation in C;\
~ [string](https://github.com/tezc/sc/tree/master/string): for easy string manipulation;\
\
<ins>It has four tool windows inside:</ins>\
\
**WORLD**. *X* & *Y* coordinate of the top left corner in the global world (map) space. Use this sliders to move your map (maybe sometimes I will implement mini map). Also you can move the world using mouse, *left click* on free space and drag it. *NAME* is a world label, stored in the db and used for its selection. *WIDTH* & *HEIGHT* is the world size in pixels. Button *SAVE* inserts (updates) current world in the db. Button *CREATE NEW* creates new world. All unsaved changes will be lost. This operation does not affect the world data stored in the database. Button *CLEAR WORLD* just clear all entities from the current world. It does not remove anything in the db, you can roll back with loading this world.\
\
**ENTITY**. *ADDING SPRITE* check box switch editor to adding mode when you will add current sprite to the world by left click. *KEYWORD* filters list of sprites bellow to simplify selection and prevent UI overflow. When you select sprite from drop down you will see it and its width & height. This is your current sprite for adding.\
\
**COMPONENTS**. The corresponding *components* and *tags* for the current entity. Select the entity by left click (to make it active) and change its components. The current *ROTATION* angle and *tags* will also be used for newly added entities.\
\
**CONTROL**. Displays current world (not window) mouse *X* & *Y* position. *AUTO LAYOUT* check box allows to move tool windows to the left automatically on window resize. Drop down with all world saved in the database used for buttons bellow. Button *LOAD WORLD* loads selected world to the editor. All unsaved changes in the current world will be lost. Button *DELETE WORLD* removes selected world from the database.\
\
<ins>The editor has three mode:</ins>\
\
**Silent**. This is an intermediate mode where you cannot edit, add, or delete entities. But you can move the map with the mouse - left click and drag. To enter this mode press *ESC* or right click.\
\
**Adding**. Activates by *ADDING SPRITE* check box in the *ENTITY* tool window. Current entity sprite will be moved near mouse pointer, if you can't add it in the particular world position (due to its intersection with other sprites), it will be tinted by *red* color.\
\
**Editing**. Select entity by left click (it starts tinted by purple). Such entity is *active*. If the are active entity editor is in the editing mode. You can edit entity components through *COMPONENTS* tool window. Also you can move the entity by mouse, rotate by *LEFT* & *RIGHT* keys, and rotate fast by angle 10 using *CTRL*+(*LEFT/RIGHT*) keys pressed. To delete entity press *DEL* key.\
\
Use *CTRL*+*F* keys to turn on/off full screen mode.\
\
All worlds are stored in SQLite database. Here the structure diagram:\
\
![Database diagram](pics/db.png)\
\
Table **sprite** is just dictionary of sprites and according filenames in the *assets* folder.\
Table **tags** is a dictionary of all possible tags.\
Table **tag** is set of tags for particular entity. Its field names must repeat values from *tags* table.\
Table **world** is collection of all existing worlds.\
Tables **position** and **rotation** designed for corresponding components.\
Table **entity** unites all components together for an entity instance in the world (world_id).\
\
Diagram (for Navicat Data Modeler), creating and default data sql scripts located in the [db](https://git.sr.ht/~modevstudio/mospace/tree/master/item/db) folder of the game.\
\
<ins>settings.json file.</ins>
```json
{
	"db-path":	"../mospace/db/space.db",
	"assets-path":	"../mospace/assets/"
}
```
The editor counts on it being located next to the [mospace](https://git.sr.ht/~modevstudio/mospace) game, so relative paths should work.

[![Hits](https://hits.sh/sr.ht/~modevstudio/moeditor.svg)](https://hits.sh/sr.ht/~modevstudio/moeditor/)
[![Liberapay](https://img.shields.io/liberapay/patrons/modev.svg?logo=liberapay)](https://liberapay.com/modev/donate)
[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/L3L81NPOT7)

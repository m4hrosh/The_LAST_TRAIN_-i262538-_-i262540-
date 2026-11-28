#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
using namespace std;

void removeEntityFromRoom(char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int floor, int room, int& entityCount, int removeIndex)
{
for (int i = removeIndex; i < entityCount - 1; i++) {
roomEntities[floor][room][i] = roomEntities[floor][room][i + 1];
}
entityCount = entityCount - 1;
roomEntities[floor][room][entityCount] = ENT_NONE;
}

bool handleMoveCommand(int targetFloor, int targetRoom,int& currentFloor, int& currentRoom,int& energy, int& time,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,int& emergencyTripsLeft, bool lift2Operational)
{
char conn_type = CONN_NONE;
bool connected = isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom,
horizontalConn, conn_type);
if (connected == false) {
cout << "cannot move there: no direct passage" << endl;
return false;
}

bool allowed = canTraverse(targetFloor, targetRoom, conn_type, inventory, inventoryCount,emergencyTripsLeft, lift2Operational);
if (allowed == false) 
{
if (conn_type == CONN_LOCKED_DOOR)
{
cout << "door is locked! you need the Master Key (<)" << endl;
}
else if (conn_type == '2') {
cout << "lift 2 is offline! install fuse + get lift pass, or collect emergency card ($)" << endl;
} else {
cout << "passage blocked" << endl;
}
return false;
}

int d_energy = COST_MOVE_ORDINARY_ENERGY;
int d_time = COST_MOVE_ORDINARY_TIME;
if (conn_type == CONN_WINDOW) {
d_energy = COST_MOVE_WINDOW_ENERGY;
d_time = COST_MOVE_WINDOW_TIME;
}
else if (conn_type == '1' || conn_type == '2') 
{
d_energy = COST_MOVE_LIFT_ENERGY;
d_time = COST_MOVE_LIFT_TIME;
if (conn_type == '2' && lift2Operational == false) {
emergencyTripsLeft = emergencyTripsLeft - 1;
cout << "used 1 lift 2 emergency trip (" << emergencyTripsLeft << " left)" << endl;
}
}

currentFloor = targetFloor;
currentRoom = targetRoom;
applyResourceDelta(energy, time, d_energy, d_time);
cout << "moved to F" << currentFloor + 1 << "-R" << currentRoom + 1 << endl;
return true;
}

bool handleInspectCommand(int currentFloor, int currentRoom,
int& energy, int& time,
const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCount,
bool objectives[NUM_OBJECTIVES], int& score) {
applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);

for (int i = 0; i < entityCount; i++) {
char sym = roomEntities[currentFloor][currentRoom][i];
if (sym == ENT_CLUE_4 && objectives[OBJ_CLUE_4] == false) {
objectives[OBJ_CLUE_4] = true;
applyScoreDelta(score, SCORE_CLUE_FOUND);
cout << "discovered clue digit 4 (+10 points)" << endl;
}
else if (sym == ENT_CLUE_2 && objectives[OBJ_CLUE_2] == false)
{
objectives[OBJ_CLUE_2] = true;
applyScoreDelta(score, SCORE_CLUE_FOUND);
cout << "discovered clue digit 2 (+10 points)" << endl;
}
else if (sym == ENT_CLUE_7 && objectives[OBJ_CLUE_7] == false) {
objectives[OBJ_CLUE_7] = true;
applyScoreDelta(score, SCORE_CLUE_FOUND);
cout << "discovered clue digit 7 (+10 points)" << endl;
}
}

return true;
}

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,int& energy, int& time, int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES]) 
{
int found_index = -1;
for (int i = 0; i < entityCount; i++) {
if (roomEntities[currentFloor][currentRoom][i] == itemSymbol) {
found_index = i;
break;
}
}

if (found_index == -1) {
cout << "item '" << itemSymbol << "' is not in this room" << endl;
return false;
}
if (itemSymbol == ENT_CONTROL_PANEL || itemSymbol == ENT_PASSENGER ||
itemSymbol == ENT_CAT || itemSymbol == ENT_CABINET_TRAIN_KEY) {
cout << "cannot pick up " << getEntityName(itemSymbol) << ". try 'use' or 'unlock'" << endl;
return false;
}

if (itemSymbol == ENT_CLUE_4 || itemSymbol == ENT_CLUE_2 || itemSymbol == ENT_CLUE_7) {
cout << "clues are found automatically when you 'inspect' the room" << endl;
return false;
}

if (itemSymbol == ENT_ENERGY_PACK) {
removeEntityFromRoom(roomEntities, currentFloor, currentRoom, entityCount, found_index);
applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
cout << "collected energy pack! restored +25 energy" << endl;
return true;
}
if (itemSymbol == ENT_EMERGENCY_TOOLKIT) {
removeEntityFromRoom(roomEntities, currentFloor, currentRoom, entityCount, found_index);
applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
cout << "collected emergency toolkit! restored +15 energy" << endl;
return true;
}

if (itemSymbol == ENT_OBSERVATION_TOKEN)
{
removeEntityFromRoom(roomEntities, currentFloor, currentRoom, entityCount, found_index);
applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
cout << "collected observation token! restored +15 time" << endl;
return true;
}

bool added = addItem(inventory, inventoryCount, itemSymbol);
if (added == false) {
cout << "inventory is full!" << endl;
return false;
}

removeEntityFromRoom(roomEntities, currentFloor, currentRoom, entityCount, found_index);
applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);

if (itemSymbol == ENT_MASTER_KEY && objectives[OBJ_MASTER_KEY] == false) {
objectives[OBJ_MASTER_KEY] = true;
applyScoreDelta(score, SCORE_KEY_COLLECT);
}
else if (itemSymbol == ENT_FUSE) {
objectives[OBJ_FUSE_COLLECTED] = true;
}
else if (itemSymbol == ENT_LIFT_PASS && objectives[OBJ_LIFT_PASS] == false) {
objectives[OBJ_LIFT_PASS] = true;
applyScoreDelta(score, SCORE_LIFT_PASS);
if (objectives[OBJ_FUSE_INSTALLED] == true) {
objectives[OBJ_LIFT2_ACTIVE] = true;
}
}
else if (itemSymbol == ENT_CAT_CARRIER)
 {
objectives[OBJ_CAT_CARRIER] = true;
}
else if (itemSymbol == 'K' && objectives[OBJ_TRAIN_KEY] == false) {
objectives[OBJ_TRAIN_KEY] = true;
applyScoreDelta(score, SCORE_TRAIN_KEY);
}

cout << "collected " << getEntityName(itemSymbol) << endl;
return true;
}

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
int& energy, int& time, int& score,
char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
bool objectives[NUM_OBJECTIVES]) {
bool owned = hasItem(inventory, inventoryCount, itemSymbol);
if (owned == false) {
cout << "you do not have '" << itemSymbol << "' in your inventory" << endl;
return false;
}

if (itemSymbol == ENT_FUSE) {
if (currentFloor == 2 && currentRoom == 3) 
{
bool installed = installFuseControlPanel(inventory, inventoryCount, objectives, score);
if (installed == true) {
applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
cout << "fuse installed at control panel! (+20 points)" << endl;
return true;
}
}
cout << "you must be at the control panel in F3-R4 to install the fuse" << endl;
return false;
}

if (itemSymbol == ENT_MEDICAL_KIT) {
if (currentFloor == 3 && currentRoom == 0 && objectives[OBJ_PASSENGER_RESCUED] == false) {
removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
objectives[OBJ_PASSENGER_RESCUED] = true;
applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
cout << "injured passenger treated and rescued! (+100 points)" << endl;
return true;
}
cout << "you must be with the injured passenger in F4-R1 to use the medical kit" << endl;
return false;
}

if (itemSymbol == ENT_CAT_CARRIER) {
if (currentFloor == 2 && currentRoom == 2 && objectives[OBJ_CAT_SECURED] == false) {
removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);
objectives[OBJ_CAT_SECURED] = true;
applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
applyScoreDelta(score, SCORE_SECURE_CAT);
cout << "stranded cat safely secured in carrier! (+100 points)" << endl;
return true;
}
cout << "you must be with the cat in F3-R3 to use the cat carrier" << endl;
return false;
}

if (itemSymbol == 'K') {
if (currentFloor != 4 || currentRoom != 1) {
cout << "take the train key to the boarding platform at F5-R2!" << endl;
return false;
}

if (objectives[OBJ_PASSENGER_RESCUED] == false ||
objectives[OBJ_CAT_SECURED] == false ||
objectives[OBJ_FUSE_INSTALLED] == false ||
objectives[OBJ_LIFT_PASS] == false) 
{
cout << "cannot depart yet! complete all rescue and transit objectives first" << endl;
return false;
}

applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
if (energy <= 0 || time <= 0) {
objectives[OBJ_MISSION_FAILED] = true;
return true;
}

objectives[OBJ_TRAIN_PREPARED] = true;
applyScoreDelta(score, SCORE_PREPARE_TRAIN);
objectives[OBJ_MISSION_WON] = true;
applyScoreDelta(score, SCORE_MISSION_VICTORY);
cout << "train prepared and boarded! mission accomplished! (+200 points)" << endl;
return true;
}

cout << "nothing happens when trying to use '" << itemSymbol << "' here" << endl;
return false;
}
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
bool objectives[NUM_OBJECTIVES], int& score,
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount) 
{
if (currentFloor != 4 || currentRoom != 0) {
cout << "there is no security cabinet in this room (check F5-R1)" << endl;
return false;
}

if (objectives[OBJ_CABINET_UNLOCKED] == true) {
cout << "the security cabinet is already unlocked" << endl;
return false;
}
bool valid = verifyCabinetCode(code, objectives);
if (valid == false) {
cout << "invalid code or missing clue digits! (inspect all 3 clues first)" << endl;
return false;
}

objectives[OBJ_CABINET_UNLOCKED] = true;
applyScoreDelta(score, SCORE_CABINET_UNLOCK);
for (int i = 0; i < entityCount; i++) {
if (roomEntities[currentFloor][currentRoom][i] == ENT_CABINET_TRAIN_KEY) {
roomEntities[currentFloor][currentRoom][i] = 'K';
break;
}
}

cout << "cabinet unlocked with code 427 (+30 points) train key (K) is now inside" << endl;
return true;
}

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]) {
if (objectives[OBJ_MISSION_WON] == true || objectives[OBJ_MISSION_FAILED] == true)
 {
return true;
}
if (energy <= 0 || time <= 0) {
return true;
}
return false;
}

void printHelpMenu() {
cout << endl;
cout << "commands:" << endl;
cout << "  move <floor 1-5> <room 1-4>  - move to a connected room" << endl;
cout << "  inspect                      - search current room & reveal clues" << endl;
cout << "  collect <symbol>             - pick up an item (e.g. collect <)" << endl;
cout << "  use <symbol>                 - use inventory item (e.g. use *)" << endl;
cout << "  unlock <code>                - unlock security cabinet in F5-R1" << endl;
cout << "  map                          - show 5-floor building map" << endl;
cout << "  objectives                   - show mission checklist" << endl;
cout << "  save                         - save progress to ./out/savegame.txt" << endl;
cout << "  load                         - load progress from ./out/savegame.txt" << endl;
cout << "  help                         - show this command list" << endl;
cout << "  quit                         - exit simulation" << endl;
}

void runSimulation(int& playerFloor, int& playerRoom,
int& energy, int& time, int& score,
char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
printHeader("THE LAST TRAIN - RESCUE SIMULATION");
printHelpMenu();

char cmd[MAX_NAME_LEN];

while (checkEndConditions(energy, time, objectives) == false) {
renderDashboard(playerFloor, playerRoom, energy, time, score,
inventory, inventoryCount, emergencyTripsLeft);
cout << "enter command: " << endl;

if (!(cin >> cmd)) {
break;
}

if (stringEquals(cmd, "move") == true) {
int f_input = 0;
int r_input = 0;
if (cin >> f_input >> r_input) 
{
handleMoveCommand(f_input - 1, r_input - 1, playerFloor, playerRoom,
energy, time, horizontalConn, inventory, inventoryCount,
emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);
} else {
cin.clear();
cout << "invalid input" << endl;
}
}
else if (stringEquals(cmd, "inspect") == true) {
handleInspectCommand(playerFloor, playerRoom, energy, time,
roomEntities, entityCounts[playerFloor][playerRoom],
objectives, score);
}
else if (stringEquals(cmd, "collect") == true) {
char sym = ENT_NONE;
if (cin >> sym) {
bool collected = handleCollectCommand(sym, playerFloor, playerRoom, energy, time, score,roomEntities, entityCounts[playerFloor][playerRoom], inventory, inventoryCount, objectives);
if (collected == true && sym == ENT_EMERGENCY_CARD) {
emergencyTripsLeft = 3;
cout << "emergency access card activated: 3 emergency lift 2 trips granted!" << endl;
}
}
}
else if (stringEquals(cmd, "use") == true) {
char sym = ENT_NONE;
if (cin >> sym) {
handleUseCommand(sym, playerFloor, playerRoom, energy, time, score,
inventory, inventoryCount, objectives);
}
}
else if (stringEquals(cmd, "unlock") == true) {
char code[MAX_NAME_LEN];
if (cin >> code) 
{
trimWhitespace(code);
handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score,
roomEntities, entityCounts[playerFloor][playerRoom]);
}
}
else if (stringEquals(cmd, "map") == true) {
renderAsciiBuilding(playerFloor, playerRoom);
}
else if (stringEquals(cmd, "objectives") == true) 
{
renderObjectivesChecklist(objectives);
}
else if (stringEquals(cmd, "save") == true) 
{
bool saved = saveGameStateToFile("./out/savegame.txt", playerFloor, playerRoom,
energy, time, score, inventory, inventoryCount,
objectives, emergencyTripsLeft,
roomEntities, entityCounts);
if (saved == true) {
cout << "game saved to ./out/savegame.txt" << endl;
} else 
{
cout << "error- could not write to ./out/savegame.txt" << endl;
}
}
else if (stringEquals(cmd, "load") == true) 
{
bool loaded = loadGameStateFromFile("./out/savegame.txt", playerFloor, playerRoom,
energy, time, score, inventory, inventoryCount,
objectives, emergencyTripsLeft,
roomEntities, entityCounts);
if (loaded == true) {
cout << "game loaded from ./out/savegame.txt" << endl;
} else {
cout << "error: could not load ./out/savegame.txt" << endl;
}
}
else if (stringEquals(cmd, "help") == true) {
printHelpMenu();
}
else if (stringEquals(cmd, "quit") == true) {
cout << "exiting simulation..." << endl;
break;
} else 
{
cout << "invalid input" << endl;
}
}

if (objectives[OBJ_MISSION_WON] == false && (energy <= 0 || time <= 0)) {
objectives[OBJ_MISSION_FAILED] = true;
cout << endl;
cout << "MISSION FAILED! you ran out of energy or time." << endl;
}
else if (objectives[OBJ_MISSION_WON] == true)
 {
cout << endl;
cout << "CONGRATULATIONS! final score: " << score << " / 520" << endl;
}

writeGameSummaryReport("./out/game_summary.txt", score, energy, time,
objectives, objectives[OBJ_MISSION_WON]);
cout << "summary report saved to ./out/game_summary.txt" << endl;
}

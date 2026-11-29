#include "level.h"
#include <fstream>
using namespace std;

bool loadBuildingMap(const char* filename, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
ifstream in_file(filename);
if (!in_file.is_open()) 
{
return false;
}

for (int f = 0;f<NUM_FLOORS; f++) 
{
for (int c = 0; c<ROOMS_PER_FLOOR-1; c++) 
{
horizontalConn[f][c] =CONN_NONE;
}
for (int r = 0; r<ROOMS_PER_FLOOR; r++) 
{
entityCounts[f][r] = 0;
for (int e = 0; e<MAX_ENTITIES_PER_ROOM; e++) {
roomEntities[f][r][e]= ENT_NONE;
}
}
}

for (int f = 0; f<NUM_FLOORS; f++) {
for (int c = 0; c<ROOMS_PER_FLOOR-1; c++) 
{
char ch;
if (!(in_file >> ch)) {
in_file.close();
return false;
}
if (ch=='.') 
{
horizontalConn[f][c] = CONN_NONE;
} 
else 
{
horizontalConn[f][c] = ch;
}
}
}

int floor_idx;
int room_idx;
char symbol;
while (in_file >> floor_idx >> room_idx >> symbol) {
if (floor_idx>= 0 && floor_idx<NUM_FLOORS && room_idx>= 0 && room_idx<ROOMS_PER_FLOOR) 
{
int count = entityCounts[floor_idx][room_idx];
if (count<MAX_ENTITIES_PER_ROOM) 
{
roomEntities[floor_idx][room_idx][count] = symbol;
entityCounts[floor_idx][room_idx] = count + 1;
}
}
}

in_file.close();
return true;
}
bool loadInitialState(const char* filename, int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft){
ifstream in_file(filename);
if(!in_file.is_open()){
 return false;
 }
if(!(in_file>>playerFloor>>playerRoom>>energy>>time>>score>emergencyTripsLeft)){
 in_file.close();
 return false;
 }
inventoryCount=0;
for(int i=0;i<MAX_INVENTORY_CAPACITY;i++){
 inventory[i]=ENT_NONE;
 }
for(int i=0;i<NUM_OBJECTIVES;i++){
 int flag=0;
 if(in_file>>flag){
  if(flag!=0){
   objectives[i]=true;
   }
  else{
   objectives[i]=false;
   }
  }
 else{
  objectives[i]=false;
  }
 }
in_file.close();
return true;
}
bool validateStartingRoom(int startFloor, int startRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1]){
if(startFloor<0 || startFloor>=NUM_FLOORS || startRoom<0 || startRoom>=ROOMS_PER_FLOOR){
 return false;
 }
if(startRoom>0){
 char left_conn=horizontalConn[startFloor][startRoom-1];
 if(left_conn!=CONN_NONE && left_conn!=CONN_SOLID_WALL){
  return true;
  }
} 
if(startRoom<ROOMS_PER_FLOOR-1){
 char right_conn=horizontalConn[startFloor][startRoom];
 if(right_conn!=CONN_NONE && right_conn!=CONN_SOLID_WALL){
  return true;
  }
 }
if(startRoom==0 && startFloor!=2){
 return true;
 }
return false;
}
const char* getEntityName(char entitySymbol){
if(entitySymbol==ENT_MASTER_KEY){
 return "Master Key";
 }
else if(entitySymbol==ENT_ENERGY_PACK){
 return "Energy Pack (+25 Energy)";
 }
else if(entitySymbol==ENT_EMERGENCY_TOOLKIT){
 return "Emergency Toolkit (+15 Energy)";
 }
else if(entitySymbol==ENT_CLUE_4){
 return "Clue Digit 4";
 }
else if(entitySymbol==ENT_FUSE){
 return "Fuse";
 }
else if(entitySymbol==ENT_CAT){
 return "Stranded Cat";
 }
else if(entitySymbol==ENT_CONTROL_PANEL){
 return "Control Panel Terminal";
 }
else if(entitySymbol==ENT_LIFT_PASS){
 return "Lift Pass";
 }
else if(entitySymbol==ENT_PASSENGER){
 return "Injured Passenger";
 }
else if(entitySymbol==ENT_MEDICAL_KIT){
 return "Emergency Access Card";
 }
else if(entitySymbol==ENT_CLUE_2){
 return "Clue Digit 2";
 }
else if(entitySymbol==ENT_CLUE_7){
 return "Clue Digit 7";
 }
else if(entitySymbol==ENT_CABINET_TRAIN_KEY){
 return "Security Cabinet";
 }
else if(entitySymbol==ENT_CAT_CARRIER){
 return "Cat Carrier";
 }
else if(entitySymbol==ENT_OBSERVATION_TOKEN){
 return "Observation Token (+15 Time)";
 }
else if(entitySymbol=='K'){
 return "Train Key";
 }
else{
 return "Unkown Entity";
 }
}

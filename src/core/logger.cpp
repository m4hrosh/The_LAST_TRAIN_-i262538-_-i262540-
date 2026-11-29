#include "logger.h"
#include <fstream>
using namespace std;
 
bool saveGameStateToFile(const char* filename, int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
ofstream out_file(filename);
if(!out_file.is_open()){
 return false;
 }
out_file<<playerFloor<<" "<<playerRoom<<" "<<energy<<" "<<time<<" "<<score<<" "<<emergencyTripsLeft<<" "<<inventoryCount<<endl;
for(int i=0;i<inventoryCount;i++){
 int ascii_code=inventory[i];
 out_file<<ascii_code<<" ";
 }
out_file<<endl;
for(int i=0;i<NUM_OBJECTIVES;i++){
 if(objectives[i]==true){
  out_file<<1<<" ";
  }
 else{
  out_file<<0<<" ";
  }
 }
out_file<<endl;
for(int f=0;f<NUM_FLOORS;f++){
 for(int r=0;r<ROOMS_PER_FLOOR;r++){
  out_file<<entityCounts[f][r];
  for(int e=0;e<entityCounts[f][r];e++){
   int ascii_code=entityEntities[f][r][e];
   out_file<<" "<<ascii_code;
   }
  out_file<<endl;
  }
 }
out_file.close();
return true;
}
bool loadGameStateFromFile(const char* filename, int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
ifstream in_file(filename);
if(!in_file.is_open()){
 return false;
 }
if(!(in_file>>playerFloor>>playerRoom>>energy>>time>>score>>emergencyTripsLeft>>inventoryCount)){
 in_file.close();
 return false;
 }
if(inventoryCount<0 || inventoryCount>MAX_INVENTORY_CAPACITY){
 in_file.close();
 return false;
 }
for(int i=0;i<MAX_INVENTORY_CAPACITY;i++){
 inventory[i]=ENT_NONE;
 }
for(int i=0;i<inventoryCount;i++){
 int ascii_code=0;
 in_file>>ascii_code;
 char item_char=ascii_code;
 inventory[i]=item_char;
 }
for(int i=0;i<NUM_OBJECTIVES;i++){
 int flag=0;
 in_file>>flag;
 if(flag!=0){
  objectives[i]=true;
  }
 else{
  objectives[i]=false;
  }
 }
for(int f=0;f<NUM_FLOORS;f++){
 for(int r=0;r<ROOMS_PER_FLOOR;r++){
  int count=0;
  in_file>>count;
  if(count<0){
   count=0;
   }
  if(count>MAX_ENTITIES_PER_ROOM){
   count=MAX_ENTITIES_PER_ROOM;
   }
  entityCounts[f][r]=count;
  for(int e=0;e<MAX_ENTITIES_PER_ROOM;e++){
   roomEntities[f][r][e]=ENT_NONE;
   }
  for(int e=0;e<count;e++){
   int ascii_code=0;
   in_file>>ascii_code;
   if(e<MAX_ENTITIES_PER_ROOM){
    char ent_char=ascii_code;
    roomEntities[f][r][e]=ent_char;
    }
   }
  }
 }
in_file.close();
return true;
}
void writeGameSummaryReport(const char* filename, int score, int remainingEnergy, int remainingTime, const bool objectives[NUM_OBJECTIVES], bool victory){
ofstream out_file(filename);
if(!out_file.is_open()){
 return;
 }
out_file<<"========================================"<<endl;
out_file<<"      THE LAST TRAIN - GAME SUMMARY     "<<endl;
out_file<<"========================================"<<endl;
if(victory==true){
 out_file<<"outcome          : victory"<<endl;
 }
else{
 out_file<<"outcome          : defeat"<<endl;
 }
out_file<<"final score      : "<<score<<" / 520"<<endl;
out_file<<"remaining energy : "<<remainingEnergy<<endl;
out_file<<"remaining time   : "<<remainingTime<<endl;
out_file<<endl;
out_file<<"--- Mission Objectives Audit ---"<<endl;

if(objectives[OBJ_MASTER_KEY]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Master Key Collected"<<endl;

if(objectives[OBJ_CLUE_4]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Clue Digit 4 Found (F3-R2)"<<endl;

if(objectives[OBJ_CLUE_2]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Clue Digit 2 Found (F4-R3)"<<endl;

if(objectives[OBJ_CLUE_7]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Clue Digit 7 Found (F5-R1)"<<endl;

if(objectives[OBJ_CABINET_UNLOCKED]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Security Cabinet Unlocked (Code 427)"<<endl;

if(objectives[OBJ_TRAIN_KEY]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Train Key Aquired"<<endl;

if(objectives[OBJ_FUSE_INSTALLED]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Fuse Installed at Control Panel (F3-R4)"<<endl;

if(objectives[OBJ_LIFT_PASS]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Lift Pass Collected (F3-R4)"<<endl;

if(objectives[OBJ_PASSENGER_RESCUED]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Injured Passenger Rescued (F4-R1)"<<endl;

if(objectives[OBJ_CAT_SECURED]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Stranded Cat Secured (F3-R3)"<<endl;

if(objectives[OBJ_TRAIN_PREPARED]==true) out_file<<"[DONE] ";
else out_file<<"[MISS] ";
out_file<<"Final Train Prepared & Boarded (F5-R2)"<<endl;
 
out_file<<"========================================"<<endl;
out_file.close();
}

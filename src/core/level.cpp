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
playerFloor=0;
playerRoom=0;
energy=INITIAL_ENERGY;
time=INITIAL_TIME;
score=INITIAL_SCORE;
emergencyTripsLeft=0;
inventoryCount=0;
for(int i=0;i<MAX_INVENTORY_CAPACITY;i++){
 inventory[i]=ENT_NONE;
 }
for(int i=0;i<NUM_OBJECTIVES;i++){
 objectives[i]=false;
 }
char line[MAX_LINE_LEN];
bool read_any=false;
while(in_file.getline(line, MAX_LINE_LEN)){
 int colon_pos=-1;
 int i=0;
 while(line[i]!='\0'){
  if(line[i]==':'){
   colon_pos=i;
   break;
   }
  i++;
  }
 if(colon_pos==-1){
  continue;
  }
 char key[MAX_LINE_LEN];
 char val[MAX_LINE_LEN];
 int k=0;
 for(int j=0;j<colon_pos && k<MAX_LINE_LEN-1;j++){
  key[k++]=line[j];
  }
 key[k]='\0';
 int v=0;
 for(int j=colon_pos+1;line[j]!='\0' && v<MAX_LINE_LEN-1;j++){
  val[v++]=line[j];
  }
 val[v]='\0';
 int k_start=0;
 while(key[k_start]==' ' || key[k_start]=='\t' || key[k_start]=='\r' || key[k_start]=='\n'){
  k_start++;
  }
 int k_end=0;
 while(key[k_end]!='\0'){
  k_end++;
  }
 while(k_end>k_start && (key[k_end-1]==' ' || key[k_end-1]=='\t' || key[k_end-1]=='\r' || key[k_end-1]=='\n')){
  k_end--;
  }
 int k_len=0;
 for(int j=k_start;j<k_end;j++){
  key[k_len++]=key[j];
  }
 key[k_len]='\0';
 if(key[0]=='\0'){
  continue;
  }
 int v_start=0;
 while(val[v_start]==' ' || val[v_start]=='\t' || val[v_start]=='\r' || val[v_start]=='\n'){
  v_start++;
  }
 int v_end=0;
 while(val[v_end]!='\0'){
  v_end++;
  }
 while(v_end>v_start && (val[v_end-1]==' ' || val[v_end-1]=='\t' || val[v_end-1]=='\r' || val[v_end-1]=='\n')){
  v_end--;
  }
 int v_len=0;
 for(int j=v_start;j<v_end;j++){
  val[v_len++]=val[j];
  }
 val[v_len]='\0';
 read_any=true;
 bool is_yes=(val[0]=='Y' || val[0]=='y' || val[0]=='1');
 if(key[0]=='I' && key[8]=='E'){
  energy=atoi(val);
  }
 else if(key[0]=='I' && key[8]=='T'){
  time=atoi(val);
  }
 else if(key[0]=='I' && key[8]=='S'){
  score=atoi(val);
  }
 else if(key[0]=='E' && key[10]=='T'){
  emergencyTripsLeft=atoi(val);
  }
 else if(key[0]=='S' && key[5]=='R' && (val[0]=='F' || val[0]=='f')){
  int f=atoi(val+1)-1;
  int r_pos=-1;
  int p=1;
  while(val[p]!='\0'){
   if(val[p]=='R' || val[p]=='r'){
    r_pos=p;
    break;
    }
   p++;
   }
  if(r_pos!=-1){
   int r=atoi(val+r_pos+1)-1;
   if(f>=0 && f<NUM_FLOORS && r>=0 && r<ROOMS_PER_FLOOR){
    playerFloor=f;
    playerRoom=r;
    }
   }
  }
 else if(key[0]=='I' && key[8]=='I' && !(val[0]=='N' && val[1]=='O' && val[2]=='N' && val[3]=='E') && !(val[0]=='n' && val[1]=='o' && val[2]=='n' && val[3]=='e')){
  for(int j=0;val[j]!='\0' && inventoryCount<MAX_INVENTORY_CAPACITY;j++){
   if(val[j]!=' ' && val[j]!=','){
    inventory[inventoryCount++]=val[j];
    }
   }
  }
 else if(key[0]=='P' && key[10]=='R'){
  objectives[OBJ_PASSENGER_RESCUED]=is_yes;
  }
 else if(key[0]=='C' && key[4]=='R'){
  objectives[OBJ_CAT_SECURED]=is_yes;
  }
 else if(key[0]=='C' && key[8]=='U'){
  objectives[OBJ_CABINET_UNLOCKED]=is_yes;
  }
 else if(key[0]=='T' && key[6]=='K'){
  objectives[OBJ_TRAIN_KEY]=is_yes;
  }
 else if(key[0]=='F' && key[5]=='I'){
  objectives[OBJ_FUSE_INSTALLED]=is_yes;
  }
 else if(key[0]=='L' && key[5]=='P'){
  objectives[OBJ_LIFT_PASS]=is_yes;
  }
 else if(key[0]=='T' && key[6]=='P'){
  objectives[OBJ_TRAIN_PREPARED]=is_yes;
  }
 }
in_file.close();
return read_any;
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

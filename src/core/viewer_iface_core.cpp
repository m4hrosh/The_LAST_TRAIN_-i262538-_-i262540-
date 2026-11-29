#include "viewer_iface.h"
#include "util.h"
void printRoomTitle(int floor, int room){
const char* room_names[NUM_FLOORS][ROOMS_PER_FLOOR]={{"Entrance Lobby", "Reception", "Waiting Area", "Utility Room"}, {"Lounge", "Archive", "Lab", "Meeting Room"}, {"Stairwell Annex", "Security Vestibule", "Animal Room", "Control Room"}, {"First Aid Station", "Medical Room", "Maintenence Corridor", "Office"}, {"Security Room", "Training Boarding Platform", "Storage ROom", "Observation Deck"}};
if(floor>=0 && floor<NUM_FLOORS && room>=0 && room<ROOMS_PER_FLOOR){
 cout<<room_names[floor][room];
 }
else{
 cout<<"Unknown Room";
 }
}
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft){
cout<<endl;
cout<<"----------------------------------------"<<endl;
cout<<"location : F"<<playerFloor+1<<"-R"<<playerRoom+1<<" (";
printRoomTitle(playerFloor, playerRoom);
cout<<")"<<endl;
cout<<"energy   : "<<energy<<" / "<<MAX_ENERGY<<" | time : "<<time<<" | score : "<<score<<" / 520"<<endl;
cout<<"lift 2 emergency trips left : "<<emergencyTripsLeft<<endl;
cout<<"inventory ("<<inventoryCount<<" / "<<MAX_INVENTORY_CAPACITY<<"): ";
if(inventoryCount==0){
 cout<<"empty";
 }
else{
 for(int i=0;i<inventoryCount;i++){
  cout<<"["<<inventory[i]<<" "<<getEntityName(inventory[i])<<"] ";
  }
 }
cout<<endl;
cout<<"----------------------------------------"<<endl;
}
void renderRoomDetails(int floor, int room, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount){
cout<<"room F"<<floor+1<<"-R"<<room+1<<" (";
printRoomTitle(floor, room);
cout<<") contains:"<<endl;
if(entityCount<=0){
 cout<<"  - nothing visible here"<<endl;
 return;
 }
for(int i=0;i<entityCount;i++){
 char sym=roomEntities[floor][room][i];
 cout<<"  - ["<<sym<<"] "<<getEntityName(sym)<<endl;
 }
}
void renderAsciiBuilding(int playerFloor, int playerRoom)
{
cout<<endl;
cout<<"=== Facility Blueprint ==="<<endl;
cout<<"+-----------------+-----------------+-----------------+-----------------+"<<endl;
cout<<"| f5-r1 [7][a]  d | f5-r2 [train] d | f5-r3 [@]     w | f5-r4 [&]     | [l2]"<<endl;
cout<<"+-------s3--------+-----------------+-----------------+-----------------+"<<endl;
cout<<"| f4-r1 [!]     w | f4-r2 [%][$]  # | f4-r3 [2]     d | f4-r4         | [l2]"<<endl;
cout<<"+-------s2--------+-----------------+-----------------+-----------------+"<<endl;
cout<<"| f3-r1         l | f3-r2 [4][*]  w | f3-r3 [c]     d | f3-r4 [;][(]  |"<<endl;
cout<<"+-----------------+-----------------+-----------------+-----------------+"<<endl;
cout<<"| f2-r1         d | f2-r2 [l1]    | | f2-r3 [+]     d | f2-r4         | [l2]"<<endl;    
 cout<<"+-------s1--------+-----------------+-----------------+-----------------+"<<endl;
cout<<"| f1-r1 [start] w | f1-r2 [<]     | | f1-r3         d | f1-r4 [])) ]  |"<<endl;
cout<<"+-----------------+-----------------+-----------------+-----------------+"<<endl;
cout<<endl;
cout<<"Current Position Grid (You Are At *):"<<endl;
for(int f=NUM_FLOORS-1;f>=0;f--){
 cout<<"floor "<<(f+1)<<": ";
for(int r=0;r< ROOMS_PER_FLOOR;r++){
  if(f==playerFloor && r==playerRoom){
    cout<<"[*f"<<(f+1)<<"-r"<<(r+1)<<"*] ";
    }
  else{
    cout<<"[ f"<<(f+1)<<"-r"<<(r+1)<<" ] ";
    }
   }
 cout<<endl;
 }
}
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
cout<<endl;
cout<<"=== MISSION OBJECTIVES ==="<<endl;
if(objectives[OBJ_MASTER_KEY]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Find Master Key (<)"<<endl;

if(objectives[OBJ_CLUE_4]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Discover Clue Digit 4"<<endl;

if(objectives[OBJ_CLUE_2]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Discover Clue Digit 2"<<endl;

if(objectives[OBJ_CLUE_7]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Discover Clue Digit 7"<<endl;

if(objectives[OBJ_CABINET_UNLOCKED]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Unlock Cabinet (Code 427)"<<endl;

if(objectives[OBJ_TRAIN_KEY]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Aquire Train Key (K)"<<endl;

if(objectives[OBJ_FUSE_INSTALLED]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Install Fuse (*) at Control Panel"<<endl;

if(objectives[OBJ_LIFT_PASS]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Collect Lift Pass (()"<<endl;

if(objectives[OBJ_PASSENGER_RESCUED]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Rescue Injured Passenger (!)"<<endl;

if(objectives[OBJ_CAT_SECURED]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Secure Stranded Cat (~)"<<endl;

if(objectives[OBJ_TRAIN_PREPARED]==true) cout<<"[X]";
else cout<<"[ ] ";
cout<<"Prepare & Board Train at F5-R2"<<endl;
}
// Terminal UI and dashboard rendering using primitive parameters

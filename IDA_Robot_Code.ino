#include <PULSE.h>

PULSE pulse; 

// --- TUNING PARAMETERS ---
int driveSpeed = 30;      
int approachSpeed = 15;   
int stopDistance = 10;    
int detectDistance = 35;  
long searchTimeLimit = 4500; // Drive for 4.5 seconds before trying a new direction

int collectorInPos = 180; 
int collectorStart = 90;  
int shovelUpPos = 160;    
int shovelDownPos = 20;   

unsigned long startTime;

void setup() {
  pulse.PulseBegin();    
  // Initial Startup positions
  pulse.setServoPosition(1, collectorStart);
  pulse.setServoPosition(2, shovelDownPos);
  pulse.setServoPosition(3, shovelDownPos);
  
  startTime = millis(); 
  delay(1000); 
}

void loop() {
  // Read distance from Port 3
  int distance = pulse.readSonicSensorCM(3);

  // --- PHASE 1: SCOUR (Looking for things) ---
  if (distance > detectDistance || distance == 0) {
    
    // If we've driven straight too long without seeing anything, turn!
    if (millis() - startTime > searchTimeLimit) {
      pulse.setMotorPowers(driveSpeed, driveSpeed); // Pivot turn to find a new path
      delay(900);                    // Adjust for ~90 degree turn
      startTime = millis();          // Reset clock to drive straight again
    } else {
      pulse.setMotorPowers(driveSpeed, -driveSpeed); // Search forward
    }
  } 
  
  // --- PHASE 2: DETECT & APPROACH ---
  else if (distance <= detectDistance && distance > stopDistance) {
    // We found a piece! Drive toward it slowly.
    // We reset the timer here so the robot doesn't "Scour-Turn" while approaching.
    startTime = millis(); 
    pulse.setMotorPowers(approachSpeed, approachSpeed);
  } 
  
  // --- PHASE 3: HARVEST & RESET ---
  else if (distance <= stopDistance && distance > 0) {
    // 1. STOP
    pulse.setMotorPowers(0, 0); 
    
    // 2. COLLECT: Pull the piece in
    pulse.setServoPosition(1, collectorInPos);
    delay(2000); 
    
    // 3. DUMP: Lift shovel to drop piece into robot
    pulse.setServoPosition(2, shovelUpPos);
    pulse.setServoPosition(3, shovelUpPos);
    delay(1500); 
    
    // 4. RESET: Return to normal state
    pulse.setServoPosition(2, shovelDownPos); // Shovel down first
    pulse.setServoPosition(3, shovelDownPos);
    delay(1000); 
    pulse.setServoPosition(1, collectorStart); // Collector back out
    delay(500);
    
    // 5. RESUME: Reset timer so we start a fresh "Scour" run
    startTime = millis(); 
    
    // The code now loops back to Phase 1 automatically!
  }
}

// //SCRIPT 2 IF SCRIPT 1 DOESNT WORK

// #include <PULSE.h>

// PULSE pulse; 

// // --- TUNING PARAMETERS ---
// int driveSpeed = 35;      // Bumping to 35 to ensure it has enough torque
// int approachSpeed = 20;   
// int stopDistance = 12;    // Increased slightly to prevent crashing
// int detectDistance = 35;  
// long searchTimeLimit = 4000; 

// unsigned long startTime;

// void setup() {
//   pulse.PulseBegin();
//   Serial.begin(9600); // For debugging tomorrow!
//   startTime = millis(); 
//   delay(1000); 
// }

// void loop() {
//   int distance = pulse.readSonicSensorCM(3);

//   // DEBUG: Open Serial Monitor tomorrow to see this!
//   Serial.print("Distance: "); Serial.println(distance);

//   // --- PHASE 1: SCOUTING ---
//   // If nothing is seen (distance is 0 or > 35)
//   if (distance > detectDistance || distance == 0) {
    
//     if (millis() - startTime > searchTimeLimit) {
//       // TURN PHASE
//       pulse.setMotorPowers(30, 30); // You said (30, 30) turns, so we keep it!
//       delay(800);
//       startTime = millis();
//     } else {
//       // DRIVE STRAIGHT PHASE
//       // If (30, -30) drives straight, we use that here.
//       pulse.setMotorPowers(driveSpeed, -driveSpeed); 
//     }
//   } 
  
//   // --- PHASE 2: APPROACHING ---
//   else if (distance <= detectDistance && distance > stopDistance) {
//     // IMPORTANT: Signs must match Phase 1 Drive!
//     // We use (speed, -speed) so it keeps going straight toward the object.
//     pulse.setMotorPowers(approachSpeed, -approachSpeed);
//     startTime = millis(); // Keep resetting timer so it doesn't turn while approaching
//   } 
  
//   // --- PHASE 3: HARVESTING ---
//   else if (distance <= stopDistance && distance > 2) { 
//     // Added "distance > 2" so it doesn't trigger on sensor errors/0
//     pulse.setMotorPowers(0, 0); 
    
//     // --- Your Servo Sequence ---
//     pulse.setServoPosition(1, 180); // Collector In
//     delay(2000); 
//     pulse.setServoPosition(2, 160); // Shovel Up
//     pulse.setServoPosition(3, 160);
//     delay(1500); 
//     pulse.setServoPosition(2, 20);  // Shovel Down
//     pulse.setServoPosition(3, 20);
//     delay(1000); 
//     pulse.setServoPosition(1, 90);  // Collector Reset
    
//     startTime = millis(); 
//   }
// }

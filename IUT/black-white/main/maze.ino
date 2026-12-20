/*
 * Maze solving and path optimization (Loop Resolution)
 */

// Simplifies the path when a dead-end ('B') is encountered
void simplifyPath() 
{
  // We need at least 3 steps to perform a simplification (e.g., L + B + L)
  if (pathLength < 3 || path[pathLength - 2] != 'B') return;

  int totalAngle = 0;
  
  // Calculate the net turn angle of the last 3 actions
  for (int i = 1; i <= 3; i++) {
    switch (path[pathLength - i]) {
      case 'R': totalAngle += 90;  break;
      case 'L': totalAngle += 270; break; // Left is +270 or -90
      case 'B': totalAngle += 180; break;
      case 'S': totalAngle += 0;   break;
    }
  }

  // Find the single action that matches the net angle
  totalAngle = totalAngle % 360;
  char newTurn = 'S';
  
  if (totalAngle == 90)       newTurn = 'R';
  else if (totalAngle == 180)  newTurn = 'B';
  else if (totalAngle == 270)  newTurn = 'L';
  else if (totalAngle == 0)    newTurn = 'S';

  // Replace the 3 actions with the single optimized action
  path[pathLength - 3] = newTurn;
  pathLength -= 2; // Reduce path length by 2
}

// Store a newly taken turn
void logTurn(char turn) 
{
  path[pathLength] = turn;
  pathLength++;
  simplifyPath(); // Check if this turn creates a loop to resolve
}
// ---------- map / state ----------
const int GRID_ROWS = 32;
const int GRID_COLS = 32;

const int8_t CELL_UNKNOWN = -1;
const int8_t CELL_VALID   =  1;
const int8_t CELL_WALL    =  0;

int8_t mapGrid[GRID_ROWS][GRID_COLS];

int shipRow = GRID_ROWS / 2;
int shipCol = GRID_COLS / 2;

int lastFront = -1;
int lastLeft  = -1;
int lastRight = -1;
bool haveLastReadings = false;

const int minDistance          = 30;  // cm
const int sameReadingTolerance = 1;   // cm
const int autonomousSpeed      = 150; // duty
const int moveTimeMs           = 400;



Orientation shipOrientation = ORIENT_FORWARD;


const char* getOrientationAsString(Orientation o) {
  switch (o) {
    case ORIENT_FORWARD: return "FORWARD";
    case ORIENT_LEFT:    return "LEFT";
    case ORIENT_RIGHT:   return "RIGHT";
  }
  return "UNKNOWN";
}

// Returns false when the move is rejected for the current orientation.
bool deltaForDirection(Direction dir, int &dRow, int &dCol) {
  switch (shipOrientation) {
    case ORIENT_FORWARD:
      if (dir == DIR_FORWARD) { dRow =  1; dCol =  0; return true; }
      if (dir == DIR_RIGHT)   { dRow =  0; dCol =  1; return true; }
      if (dir == DIR_LEFT)    { dRow =  0; dCol = -1; return true; }
      break;

    case ORIENT_LEFT:
      if (dir == DIR_FORWARD) { dRow =  0; dCol = -1; return true; }
      if (dir == DIR_RIGHT)   { dRow = -1; dCol =  0; return true; }
      if (dir == DIR_LEFT)    { return false; }  // rejected: would circle left
      break;

    case ORIENT_RIGHT:
      if (dir == DIR_FORWARD) { dRow =  0; dCol =  1; return true; }
      if (dir == DIR_LEFT)    { dRow = -1; dCol =  0; return true; }
      if (dir == DIR_RIGHT)   { return false; }  // rejected: would circle right
      break;
  }

  return false;
}

void updateOrientation(Direction dir) {
  switch (shipOrientation) {
    case ORIENT_FORWARD:
      if (dir == DIR_LEFT)  shipOrientation = ORIENT_LEFT;
      if (dir == DIR_RIGHT) shipOrientation = ORIENT_RIGHT;
      break;

    case ORIENT_LEFT:
      if (dir == DIR_RIGHT) shipOrientation = ORIENT_FORWARD;
      break;

    case ORIENT_RIGHT:
      if (dir == DIR_LEFT) shipOrientation = ORIENT_FORWARD;
      break;
  }
}

bool canMoveDirection(Direction dir) {
  int dRow, dCol;
  if (!deltaForDirection(dir, dRow, dCol)) {
    return false;
  }
  return canMoveInto(shipRow + dRow, shipCol + dCol);
}

void markCloseWall(Direction dir, int distance) {
  if (distance >= minDistance) return;

  int dRow, dCol;
  if (!deltaForDirection(dir, dRow, dCol)) {
    return;  // this direction is rejected for the current orientation
  }

  markWall(shipRow + dRow, shipCol + dCol);
}

// Call once from setup()
void initializeMap() {
  for (int r = 0; r < GRID_ROWS; r++) {
    for (int c = 0; c < GRID_COLS; c++) {
      mapGrid[r][c] = CELL_UNKNOWN;
    }
  }
  mapGrid[shipRow][shipCol] = CELL_VALID;
  haveLastReadings = false;
}

// Replace this with your real FlySky switch reading.
// Return true when the remote override switch is ON.
bool remoteOverrideActive() {
  return isOverrideSwitchUsed();
}

bool insideGrid(int row, int col) {
  return row >= 0 && row < GRID_ROWS && col >= 0 && col < GRID_COLS;
}

void markWall(int row, int col) {
  if (insideGrid(row, col)) {
    mapGrid[row][col] = CELL_WALL;
  }
}

bool canMoveInto(int row, int col) {
  if (!insideGrid(row, col)) return false;
  return mapGrid[row][col] != CELL_WALL;
}

Direction pickDirection(int front, int left, int right) {
  if (front > minDistance && canMoveDirection(DIR_FORWARD)) {
    return DIR_FORWARD;
  }
  if (right > minDistance && canMoveDirection(DIR_RIGHT)) {
    return DIR_RIGHT;
  }
  if (left > minDistance && canMoveDirection(DIR_LEFT)) {
    return DIR_LEFT;
  }
  return DIR_NONE;
}

void driveOneCell(Direction dir) {
  switch (dir) {
    case DIR_FORWARD:
      MoveForward(autonomousSpeed);
      break;
    case DIR_RIGHT:
      MoveRight(autonomousSpeed);
      break;
    case DIR_LEFT:
      MoveLeft(autonomousSpeed);
      break;
    default:
      return;
  }

  delay(moveTimeMs);
  Stop();
}

void applyMoveToMap(Direction dir) {
  int dRow, dCol;
  if (!deltaForDirection(dir, dRow, dCol)) {
    return;
  }

  shipRow += dRow;
  shipCol += dCol;

  updateOrientation(dir);
}

void moveAutonomously() {
  if (remoteOverrideActive()) {
    Stop();
    Serial.println("Remote override active - autonomous movement stopped");
    return;
  }

  Serial.printf("Current orientation: %s\n", getOrientationAsString(shipOrientation));

  int front = getFrontDistance();
  int left  = getLeftDistance();
  int right = getRightDistance();

  Serial.printf(
    "Distance From Front: %d cm , distance from left: %d cm , Distance From Right: %d cm \n",
    front, left, right
  );

  bool sameReadings =
    haveLastReadings &&
    abs(front - lastFront) <= sameReadingTolerance &&
    abs(left  - lastLeft)  <= sameReadingTolerance &&
    abs(right - lastRight) <= sameReadingTolerance;

  lastFront = front;
  lastLeft  = left;
  lastRight = right;
  haveLastReadings = true;

  if (sameReadings) {
    mapGrid[shipRow][shipCol] = CELL_WALL;

    MoveBackward(autonomousSpeed);
    delay(moveTimeMs);
    Stop();

    // Move backward one cell, opposite the current forward direction.
    if (shipOrientation == ORIENT_FORWARD && canMoveInto(shipRow - 1, shipCol)) {
      shipRow--;
    } else if (shipOrientation == ORIENT_LEFT && canMoveInto(shipRow, shipCol + 1)) {
      shipCol++;
    } else if (shipOrientation == ORIENT_RIGHT && canMoveInto(shipRow, shipCol - 1)) {
      shipCol--;
    }

    Serial.println("Same readings in all directions - marked wall and moved backward");
    Serial.printf("New orientation: %s\n", getOrientationAsString(shipOrientation));
    return;
  }

  mapGrid[shipRow][shipCol] = CELL_VALID;

  markCloseWall(DIR_FORWARD, front);
  markCloseWall(DIR_LEFT, left);
  markCloseWall(DIR_RIGHT, right);

  Direction chosen = pickDirection(front, left, right);

  if (chosen == DIR_NONE) {
    Stop();
    Serial.println("No valid direction found");
    return;
  }

  driveOneCell(chosen);
  applyMoveToMap(chosen);

  Serial.printf("Moved. New position: row=%d col=%d\n", shipRow, shipCol);
  Serial.printf("New orientation: %s\n", getOrientationAsString(shipOrientation));
}
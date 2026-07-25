#include "Collision.h"

// All Collision functionality is implemented inline in Collision.h since
// these are tiny, hot-path math checks called every frame for every entity
// pair. This translation unit exists to keep the project structure
// consistent (every header has a matching .cpp) and as the natural place to
// add non-trivial collision logic (e.g. swept/continuous collision) later.

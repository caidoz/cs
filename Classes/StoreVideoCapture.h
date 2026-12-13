#pragma once
#include <string>
// Optional deterministic movie-export clock; never writes outside the selected
// disposable capture account and never records other applications' audio.
namespace StoreVideoCapture {
extern int frame;
extern bool audioActive;
void cue(const std::string& path,float gain);
}

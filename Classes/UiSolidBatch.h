#pragma once
// Scope only contiguous solid geometry; end before text, artwork or a camera change.
void BeginUiSolidBatch();
void EndUiSolidBatch();
struct UiSolidBatch {
 bool active=true;
 UiSolidBatch(){BeginUiSolidBatch();}
 void finish(){if(active){EndUiSolidBatch();active=false;}}
 ~UiSolidBatch(){finish();}
 UiSolidBatch(const UiSolidBatch&)=delete;
 UiSolidBatch& operator=(const UiSolidBatch&)=delete;
};

#pragma once
namespace NativeArtworkScale {
struct Extent {float width=1,height=1;int widest=-1,tallest=-1;};
bool auditReferences(); // Read-only explicit QA: never recalibrates authored scales.
const Extent& crew();
const Extent& interior();
float crewBox(float width,float height);
float crewCard(float resolutionScale);
float room(int castle,float castlePixelScale,float resolutionScale);
float gear(float resolutionScale=1.f);
float gearFor(int id,float resolutionScale=1.f);
}

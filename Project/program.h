#pragma once
#include "types.h"
 
WorkoutProgram generateProgram(const UserProfile& profile);
void           printProgram   (const WorkoutProgram& program);
std::string    serializeProgram  (const WorkoutProgram& prog);
bool           deserializeProgram(const std::string& data, WorkoutProgram& prog);
bool           analyzeAndAdjustProgram(const ProgressData& pd,
                                       WorkoutProgram& program,
                                       const UserProfile& profile);

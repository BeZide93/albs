#pragma once


namespace sead { class SystemInitializeArg; }

namespace sead { void initializeSystem(sead::SystemInitializeArg* arg); } // 0010B47C
namespace sead { void initializeSystemManagers(const sead::SystemInitializeArg& arg); } // 0010B480

#include "main.hpp"

void InstallBurnMarks(modloader::ModInfo const& info);

static modloader::ModInfo modInfo{MOD_ID, VERSION, 0};

MOD_EXTERN_FUNC void setup(CModInfo* info) noexcept {
  *info = modInfo.to_c();
  Paper::Logger::RegisterFileContextId(PaperLogger.tag);
  PaperLogger.info("Burn Marks {} setup", VERSION);
}

MOD_EXTERN_FUNC void late_load() noexcept {
  il2cpp_functions::Init();
  PaperLogger.info("Installing Burn Marks hooks...");
  InstallBurnMarks(modInfo);
  PaperLogger.info("Burn Marks loaded");
}
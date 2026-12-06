#include "ApothecaryEditor.h"
#include "PropertyEditorModule.h"
#include "FluidOunceVolumeCustomization.h"

void FApothecaryEditorModule::StartupModule()
{
	FPropertyEditorModule& PropertyModule =
		FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	PropertyModule.RegisterCustomPropertyTypeLayout(
		"FluidOunceVolume",
		FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FFluidOunceVolumeCustomization::MakeInstance)
	);
}

void FApothecaryEditorModule::ShutdownModule()
{
	if (FModuleManager::Get().IsModuleLoaded("PropertyEditor"))
	{
		FPropertyEditorModule& PropertyModule =
			FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");

		PropertyModule.UnregisterCustomPropertyTypeLayout("FluidOunceVolume");
	}
}

IMPLEMENT_MODULE(FApothecaryEditorModule, ApothecaryEditor)

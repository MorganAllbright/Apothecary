#include "../Public/BottleActorBase.h"
#include "Engine/World.h"
#include "TimerManager.h"

#if WITH_EDITOR
#include "UObject/SavePackage.h"
#include "Misc/PackageName.h"
#endif

ABottleActorBase::ABottleActorBase()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ABottleActorBase::SaveAssetToDisk(UObject* AssetToSave)
{
#if WITH_EDITOR
	if (!AssetToSave) return;

	UPackage* Package = AssetToSave->GetOutermost();
	if (Package)
	{
		Package->MarkPackageDirty();
		FString PackageFileName = FPackageName::LongPackageNameToFilename(
			Package->GetName(),
			FPackageName::GetAssetPackageExtension()
		);

		FSavePackageArgs SaveArgs;
		SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
		UPackage::SavePackage(Package, AssetToSave, *PackageFileName, SaveArgs);
	}
#endif
}

#include "BottleActorBase.h"
#include "Engine/World.h"
#include "TimerManager.h"

#if WITH_EDITOR
void ABottleActorBase::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);

    if (PropertyChangedEvent.ChangeType == EPropertyChangeType::Interactive)
    {
        return;
    }

    PendingChangedPropertyName = (PropertyChangedEvent.Property != nullptr)
        ? PropertyChangedEvent.Property->GetFName()
        : NAME_None;

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimerForNextTick(
            this,
            &ABottleActorBase::ExecuteDeferredEditorPropertyChanged
        );
    }
}

void ABottleActorBase::ExecuteDeferredEditorPropertyChanged()
{
    if (!IsValid(this))
    {
        return;
    }

    FEditorScriptExecutionGuard ScriptGuard;
    OnEditorPropertyChanged(PendingChangedPropertyName);
    PendingChangedPropertyName = NAME_None;
}
#endif


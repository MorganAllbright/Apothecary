#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BottleActorBase.generated.h"

// 1. Must be declared ABOVE ABottleActorBase and marked with USTRUCT()
USTRUCT(BlueprintType)
struct APOTHECARY_API FFluidOunceVolume
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Bottle")
	float Value = 0.0f;

	FFluidOunceVolume() = default;
	FFluidOunceVolume(float InValue) : Value(InValue) {}
	operator float() const { return Value; }
};

// 2. Now UHT recognizes FFluidOunceVolume inside ABottleActorBase
UCLASS()
class APOTHECARY_API ABottleActorBase : public AActor
{
	GENERATED_BODY()

public:
	ABottleActorBase();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Bottle", meta = (Units = "cm"))
	float BottleHeight = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Bottle")
	FFluidOunceVolume BottleVolume;

	UFUNCTION(BlueprintCallable, Category = "Bottle|Editor")
	void SaveAssetToDisk(UObject* AssetToSave);

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Bottle|Editor")
	void OnEditorPropertyChanged(FName PropertyName);
#endif

#if WITH_EDITOR
private:
	FTimerHandle EditorRebuildTimerHandle;
	FName PendingChangedPropertyName = NAME_None;
	void ExecuteDeferredEditorPropertyChanged();
#endif
};
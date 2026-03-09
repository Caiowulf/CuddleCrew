// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CardData.generated.h"

UENUM(BlueprintType)
enum class ECardType : uint8
{
	Kitty UMETA(DisplayName = "Kitty"),
	Puppy UMETA(DisplayName = "Puppy"),
	Panda UMETA(DisplayName = "Panda"),
	Raccoon UMETA(DisplayName = "Raccoon"),
	Bunny UMETA(DisplayName = "Bunny"),
	Fairy UMETA(DisplayName = "Fairy"),
	Phoenix UMETA(DisplayName = "Phoenix"),
	Unicorn UMETA(DisplayName = "Unicorn"),
	Dragon UMETA(DisplayName = "Dragon")
};


USTRUCT(BlueprintType)
struct FCardStats
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Card")
	FString CardName = TEXT("Default Card");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Card", meta = (ClampMin = "0", ClampMax = "5"))
	int32 Hearts = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Card", meta = (ClampMin = "0", ClampMax = "3"))
	int32 Draw = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Card", meta = (ClampMin = "0", ClampMax = "1"))
	int32 Trash = 0;
};


/**
 * 
 */
UCLASS(BlueprintType)
class CUDDLECREW_API UCardData : public UDataAsset
{
	GENERATED_BODY()

	public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Card")
	FCardStats Stats;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Card")
	UTexture2D* CardTexture = nullptr;
	
};

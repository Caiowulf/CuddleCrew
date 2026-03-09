// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CardData.h"
#include "CardInstance.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class CUDDLECREW_API UCardInstance : public UObject
{
	GENERATED_BODY()

	public:
	UPROPERTY(BlueprintReadWrite, Category = "Card")
	UCardData* CardDefinition = nullptr;

	// Unique ID for this instance (useful for tracking)
	UPROPERTY(BlueprintReadOnly, Category = "Card")
	FGuid InstanceID;
	
	// Constructor
	UCardInstance();
	
	// Helper functions
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Card")
	FString GetCardName() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Card")
	int32 GetHearts() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Card")
	int32 GetDraw() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Card")
	int32 GetTrash() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Card")
	UTexture2D* GetCardTexture() const;
	
};

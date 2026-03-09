// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CardInstance.h"
#include "CardManager.generated.h"

UENUM(BlueprintType)
enum class EGamePhase : uint8
{
	Buy UMETA(DisplayName = "Buy Phase"),
	Play UMETA(DisplayName = "Play Phase"),
	Trash UMETA(DisplayName = "Trash Phase"),
	Check UMETA(DisplayName = "Check Phase"),
	Won UMETA(DisplayName = "Game Won")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPhaseChanged, EGamePhase, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHeartsChanged, int32, NewHearts);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameWon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCardDrawn, UCardInstance*, Card);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCardBought, UCardInstance*, Card);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCardPlayed, UCardInstance*, Card);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCardTrashed, UCardInstance*, Card);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMarketRefilled);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeckNumberChanged);

UCLASS()
class CUDDLECREW_API ACardManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACardManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
// Game State
	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	EGamePhase CurrentPhase;
	
	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	int32 TurnNumber;
	
	UPROPERTY(BlueprintReadOnly, Category = "Game State")
	int32 TotalHearts;
	
// Card Collections
	UPROPERTY(BlueprintReadOnly, Category = "Cards")
	TArray<UCardInstance*> Deck;
	
	UPROPERTY(BlueprintReadOnly, Category = "Cards")
	TArray<UCardInstance*> Hand;
	
	UPROPERTY(BlueprintReadOnly, Category = "Cards")
	TArray<UCardInstance*> Discard;
	
	UPROPERTY(BlueprintReadOnly, Category = "Cards")
	TArray<UCardInstance*> Played;
	
	UPROPERTY(BlueprintReadOnly, Category = "Cards")
	TArray<UCardInstance*> MarketDeck;
	
	UPROPERTY(BlueprintReadOnly, Category = "Cards")
	TArray<UCardInstance*> Market;

// Card Definitions (Set in Blueprint)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Setup")
	TMap<FString, UCardData*> CardDefinitions;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Setup")
	int32 MarketSize = 6;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Setup")
	int32 StartingDeckSize = 6;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Setup")
	int32 HandSize = 3;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Setup")
	int32 WinConditionHearts = 10;

// Events
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnPhaseChanged OnPhaseChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnHeartsChanged OnHeartsChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnGameWon OnGameWon;
	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnCardDrawn OnCardDrawn;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnCardBought OnCardBought;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnCardPlayed OnCardPlayed;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnCardTrashed OnCardTrashed;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnMarketRefilled OnMarketRefilled;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnDeckNumberChanged OnDeckNumberChanged;

	
// Game Functions
	UFUNCTION(BlueprintCallable, Category = "Game")
	void InitializeGame();
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartNewGame();
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void BuyCard(int32 MarketIndex);
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void PlayCardFromHand(int32 HandIndex);
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void TrashPlayedCard(int32 PlayedIndex);
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void TrashTopDiscard();
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void EndTurn();
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void DrawCards(int32 Count);
	
	UFUNCTION(BlueprintCallable, Category = "Game")
	void DrawACard();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Game")
	bool CanBuyCard() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Game")
	bool CanPlayCard() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Game")
	bool CanTrashCard() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Game")
	bool CanEndTurn() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Game")
	UCardInstance* GetTopDiscardCard() const;

private:
	void SetPhase(EGamePhase NewPhase);
	void CheckWinCondition();
	void RefillMarket();
	void ProcessCardEffects(UCardInstance* Card);
	UCardInstance* CreateCardInstance(const FString& CardTypeName);
	void ShuffleMarketDeck();

};

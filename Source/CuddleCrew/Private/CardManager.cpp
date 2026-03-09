// Fill out your copyright notice in the Description page of Project Settings.


#include "CardManager.h"
#include "Math/RandomStream.h"

// Sets default values
ACardManager::ACardManager()
{
	PrimaryActorTick.bCanEverTick = false;
	CurrentPhase = EGamePhase::Buy;
	TurnNumber = 0;
	TotalHearts = 0;
}

// Called when the game starts or when spawned
void ACardManager::BeginPlay()
{
	Super::BeginPlay();
	InitializeGame();
}

void ACardManager::InitializeGame()
{
	// Card definitions should be set in Blueprint
	// This function can be called to reset everything
	Deck.Empty();
	Hand.Empty();
	Discard.Empty();
	Played.Empty();
	MarketDeck.Empty();
	Market.Empty();
}

void ACardManager::StartNewGame()
{
	InitializeGame();

	// Create starting deck (6 Kitties by default)
	for (int32 i = 0; i < StartingDeckSize; i++)
	{
		UCardInstance* Card = CreateCardInstance(TEXT("Kitty"));
		if (Card)
		{
			Deck.Add(Card);
		}
	}

	// Create market deck
	// Quantities from design doc
	TArray<TPair<FString, int32>> MarketCards = {
		{TEXT("Kitty"), 10},
		{TEXT("Puppy"), 6},
		{TEXT("Panda"), 4},
		{TEXT("Raccoon"), 10},
		{TEXT("Bunny"), 10},
		{TEXT("Fairy"), 6},
		{TEXT("Phoenix"), 6},
		{TEXT("Unicorn"), 4},
		{TEXT("Dragon"), 4}
	};

	for (const auto& CardPair : MarketCards)
	{
		for (int32 i = 0; i < CardPair.Value; i++)
		{
			UCardInstance* Card = CreateCardInstance(CardPair.Key);
			if (Card)
			{
				MarketDeck.Add(Card);
			}
		}
	}

	// Shuffle market deck
	ShuffleMarketDeck();

	// Fill initial market
	for (int32 i = 0; i < MarketSize && MarketDeck.Num() > 0; i++)
	{
		Market.Add(MarketDeck.Pop());
	}
	OnMarketRefilled.Broadcast();
	// Draw starting hand
	DrawCards(HandSize);

	// Set initial state
	TurnNumber = 1;
	TotalHearts = 0;
	SetPhase(EGamePhase::Buy);
}

UCardInstance* ACardManager::CreateCardInstance(const FString& CardTypeName)
{
	UCardData** FoundData = CardDefinitions.Find(CardTypeName);
	if (!FoundData || !*FoundData)
	{
		UE_LOG(LogTemp, Warning, TEXT("Card definition not found: %s"), *CardTypeName);
		return nullptr;
	}

	UCardInstance* NewCard = NewObject<UCardInstance>(this);
	NewCard->CardDefinition = *FoundData;
	return NewCard;
}

void ACardManager::ShuffleMarketDeck()
{
	int32 LastIndex = MarketDeck.Num() - 1;
	FRandomStream Stream(123456789);
	for (int32 i = 0; i <= LastIndex; i++)
	{
		int32 RandomIndex = Stream.RandRange(i, LastIndex); 
		MarketDeck.Swap(i, RandomIndex);
	}
}

void ACardManager::SetPhase(EGamePhase NewPhase)
{
	CurrentPhase = NewPhase;
	OnPhaseChanged.Broadcast(NewPhase);
}

void ACardManager::BuyCard(int32 MarketIndex)
{
	if (!CanBuyCard() || !Market.IsValidIndex(MarketIndex))
	{
		return;
	}

	// Add bought card to discard
	UCardInstance* BoughtCard = Market[MarketIndex];
	Discard.Add(BoughtCard);
	Market.RemoveAt(MarketIndex);
	OnCardBought.Broadcast(BoughtCard);
	// Refill market
	RefillMarket();
	OnDeckNumberChanged.Broadcast();
	// Move to play phase
	SetPhase(EGamePhase::Play);
}

bool ACardManager::CanBuyCard() const
{
	return CurrentPhase == EGamePhase::Buy;
}

void ACardManager::RefillMarket()
{
	while (Market.Num() < MarketSize && MarketDeck.Num() > 0)
	{
		Market.Add(MarketDeck.Pop());
	}
	OnMarketRefilled.Broadcast();
	OnDeckNumberChanged.Broadcast();
}

void ACardManager::DrawCards(int32 Count)
{
	for (int32 i = 0; i < Count; i++)
	{
		DrawACard();
	}
}

void ACardManager::DrawACard()
{
	if (Deck.Num() == 0)
	{
		if (Discard.Num() == 0)
		{
			// No more cards to draw
			return;
		}
		Deck = Discard;
		Discard.Empty();
		UE_LOG(LogTemp, Log, TEXT("Deck depleted, flipping discard pile"));
	}

	if (Deck.Num() == 0) return; 
	
	UCardInstance* DrawnCard = Deck.Pop();
	Hand.Add(DrawnCard);
	OnCardDrawn.Broadcast(DrawnCard);
	OnDeckNumberChanged.Broadcast();
}

void ACardManager::PlayCardFromHand(int32 HandIndex)
{
	if (!CanPlayCard() || !Hand.IsValidIndex(HandIndex))
	{
		return;
	}
	UCardInstance* PlayedCard = Hand[HandIndex];
	Hand.RemoveAt(HandIndex);
	Played.Add(PlayedCard);
	OnCardPlayed.Broadcast(PlayedCard);
	// Process card effects immediately
	ProcessCardEffects(PlayedCard);
	OnDeckNumberChanged.Broadcast();
}

bool ACardManager::CanPlayCard() const
{
	return CurrentPhase == EGamePhase::Play;
}

void ACardManager::ProcessCardEffects(UCardInstance* Card)
{
	if (!Card || !Card->CardDefinition)
	{
		return;
	}

	const FCardStats& Stats = Card->CardDefinition->Stats;

	// Add hearts
	TotalHearts += Stats.Hearts;
	OnHeartsChanged.Broadcast(TotalHearts);

	// Handle draw
	if (Stats.Draw > 0)
	{
		DrawCards(Stats.Draw);
	}

	// Handle trash
	if (Stats.Trash > 0)
	{
		SetPhase(EGamePhase::Trash);
	}
}

bool ACardManager::CanTrashCard() const
{
	return CurrentPhase == EGamePhase::Trash;
}

void ACardManager::TrashPlayedCard(int32 PlayedIndex)
{
	if (!CanTrashCard() || !Played.IsValidIndex(PlayedIndex))
	{
		return;
	}

	UCardInstance* Card = Played[PlayedIndex];

	// Remove hearts from this card
	if (Card && Card->CardDefinition)
	{
		TotalHearts -= Card->CardDefinition->Stats.Hearts;
		OnHeartsChanged.Broadcast(TotalHearts);
	}

	// Remove card (it's trashed permanently)
	Played.RemoveAt(PlayedIndex);
	OnDeckNumberChanged.Broadcast();
	SetPhase(EGamePhase::Play);

}

void ACardManager::TrashTopDiscard()
{
	if (Discard.Num() == 0)
	{
		return;
	}

	// Remove top card from discard
	Discard.Pop();
	OnDeckNumberChanged.Broadcast();
	SetPhase(EGamePhase::Play);
}

UCardInstance* ACardManager::GetTopDiscardCard() const
{
	if (Discard.Num() > 0)
	{
		return Discard.Last();
	}
	return nullptr;
}

void ACardManager::EndTurn()
{
	if (!CanEndTurn())
	{
		return;
	}
	
	// Check win condition
	CheckWinCondition();

	if (CurrentPhase == EGamePhase::Won)
	{
		return;
	}

	Discard.Append(Played);
	Played.Empty();
	TotalHearts = 0;
	OnHeartsChanged.Broadcast(TotalHearts);
	DrawCards(HandSize);

	// Next turn
	TurnNumber++;
	SetPhase(EGamePhase::Buy);
}

bool ACardManager::CanEndTurn() const
{
	return CurrentPhase == EGamePhase::Play && Hand.Num() == 0;
}

void ACardManager::CheckWinCondition()
{
	if (TotalHearts >= WinConditionHearts)
	{
		SetPhase(EGamePhase::Won);
		OnGameWon.Broadcast();
	}
}


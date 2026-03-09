// Fill out your copyright notice in the Description page of Project Settings.


#include "CardInstance.h"

UCardInstance::UCardInstance()
{
	InstanceID = FGuid::NewGuid();
}

FString UCardInstance::GetCardName() const
{
	if (CardDefinition)
	{
		return CardDefinition->Stats.CardName;
	}
	return TEXT("Unknown");
}

int32 UCardInstance::GetHearts() const
{
	if (CardDefinition)
	{
		return CardDefinition->Stats.Hearts;
	}
	return 0;
}

int32 UCardInstance::GetDraw() const
{
	if (CardDefinition)
	{
		return CardDefinition->Stats.Draw;
	}
	return 0;
}

int32 UCardInstance::GetTrash() const
{
	if (CardDefinition)
	{
		return CardDefinition->Stats.Trash;
	}
	return 0;
}

UTexture2D* UCardInstance::GetCardTexture() const
{
	if (CardDefinition)
	{
		return CardDefinition->CardTexture;
	}
	return nullptr;
}
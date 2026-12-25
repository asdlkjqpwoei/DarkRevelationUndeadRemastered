#pragma once
#include "Engine.h"

// Routes scene changes through the normal transition so that the outgoing scene can save and release its assets.
class MenuFlow
{
	public:
		static void Attach(Engine& Runtime, GameValue Owner, GameValue Child);
		static void ChangeScene(
			Engine& Runtime, GameValue Owner, Kind::Index SceneType, ViewInitializer InitializeView);
		static void CycleHero(Engine& Runtime, GameValue Selection, int Step);
		static void Notify(Engine& Runtime, GameValue Owner, const Wide& Message);
		static void Open(Engine& Runtime, GameValue Owner, Kind::Index Type, ViewInitializer InitializeView);
		static void ShowChoices(Engine& Runtime, GameValue Owner, GameValue List);
};

class Inventory
{
	public:
		static void Equip(Engine& Runtime, GameValue Owner, GameValue Item);
		static void Identify(Engine& Runtime, GameValue Owner, GameValue Item);
		static void Purchase(Engine& Runtime, GameValue Owner, GameValue Item, bool Gamble);
		static void SwapEquipment(Engine& Runtime, GameValue Item);
		static void Upgrade(Engine& Runtime, GameValue Owner, GameValue Item);

	protected:
		static bool CanAfford(Engine& Runtime, GameValue Owner, GameValue Cost);
		static Wide ItemName(Engine& Runtime, GameValue Item);
};

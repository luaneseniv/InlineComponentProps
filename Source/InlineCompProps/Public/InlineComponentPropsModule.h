// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"
#include "ActorDetailsDelegates.h"

DECLARE_LOG_CATEGORY_EXTERN(LogInlineComponentProps, Log, All);

class FInlineComponentPropsModule : public IModuleInterface
{
public:
	static inline FInlineComponentPropsModule& Get()
	{
		return FModuleManager::LoadModuleChecked<FInlineComponentPropsModule>("InlineComponentProps");
	}

	/** IModuleInterface implementation */
	void StartupModule() override;
	void ShutdownModule() override;
	bool SupportsDynamicReloading() override { return true; }
	/** IModuleInterface implementation */

	void RegisterCustomDetailsPanel();
	void UnregisterCustomDetailsPanel();

	void CustomizeDetailsAActor(IDetailLayoutBuilder& DetailBuilder, const FGetSelectedActors& GetSelectedActors);

private:
	FName CachedActorClassName = NAME_None;
	TSubclassOf<class UActorComponent> ComponentBaseClass = nullptr;
};

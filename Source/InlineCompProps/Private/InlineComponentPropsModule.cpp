// Copyright Epic Games, Inc. All Rights Reserved.

#include "InlineComponentPropsModule.h"
#include "Logging/LogMacros.h"
#include "ExtendedActorDetailsView.h"
#include "InlineComponentPropsSettings.h"

#define LOCTEXT_NAMESPACE "InlineComponentProps"

DEFINE_LOG_CATEGORY(LogInlineComponentProps);

void FInlineComponentPropsModule::StartupModule()
{
	RegisterCustomDetailsPanel();
}

void FInlineComponentPropsModule::ShutdownModule()
{
	UnregisterCustomDetailsPanel();
}

void FInlineComponentPropsModule::RegisterCustomDetailsPanel()
{
	const UInlineComponentPropsSettings& Settings = UInlineComponentPropsSettings::Get();
	const TSubclassOf<AActor> AllowedActorClass = Settings.GetAllowedActorClass();
	ComponentBaseClass = Settings.GetComponentBaseClass();
	if (!AllowedActorClass || !ComponentBaseClass)
	{
		return;
	}

	// Caches the actor class name for unregistering
	CachedActorClassName = AllowedActorClass->GetFName();

	FPropertyEditorModule& PropEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	PropEditorModule.RegisterCustomClassLayout(
		CachedActorClassName,
		FOnGetDetailCustomizationInstance::CreateStatic(&FExtendedActorDetailsView::MakeInstance, ComponentBaseClass));

	PropEditorModule.NotifyCustomizationModuleChanged();
}

void FInlineComponentPropsModule::UnregisterCustomDetailsPanel()
{
	if (CachedActorClassName.IsNone())
	{
		return;
	}
	
	FPropertyEditorModule& PropEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	
	PropEditorModule.UnregisterCustomClassLayout(CachedActorClassName);
	CachedActorClassName = NAME_None;
	ComponentBaseClass = nullptr;

}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FInlineComponentPropsModule, InlineComponentProps)
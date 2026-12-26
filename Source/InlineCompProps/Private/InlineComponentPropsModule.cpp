// Copyright Epic Games, Inc. All Rights Reserved.

#include "InlineComponentPropsModule.h"
#include "Logging/LogMacros.h"
#include "ExtendedActorDetailsView.h"
#include "InlineComponentPropsSettings.h"
#include "InlineComponentPropsUtilities.h"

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

	if (CachedActorClassName == AActor::StaticClass()->GetFName())
	{
		/**
		 * Create an extra details view for AActor class due to lost Transform tab (and some other tabs) issue
		 * if we register custom details view with ClassName = "AActor" in RegisterCustomClassLayout("Actor",...)
		 * 
		 * FPropertyEditorModule::ClassNameToDetailLayoutNameMap is a map so
		 * the engine's ActorDetails::CustomizeDetails() will be completely replaced by FExtendedActorDetailsView::CustomizeDetails()
		*/
		OnExtendActorDetails.AddRaw(this, &FInlineComponentPropsModule::CustomizeDetailsAActor);
	}
	else
	{
		// Register custom details view for AActor's subclasses
		PropEditorModule.RegisterCustomClassLayout(
			CachedActorClassName,
			FOnGetDetailCustomizationInstance::CreateStatic(&FExtendedActorDetailsView::MakeInstance, ComponentBaseClass));
	}

	PropEditorModule.NotifyCustomizationModuleChanged();
}

void FInlineComponentPropsModule::UnregisterCustomDetailsPanel()
{
	if (CachedActorClassName.IsNone())
	{
		return;
	}
	
	if (CachedActorClassName == AActor::StaticClass()->GetFName())
	{
		OnExtendActorDetails.RemoveAll(this);
	}
	else
	{
		FPropertyEditorModule& PropEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
		PropEditorModule.UnregisterCustomClassLayout(CachedActorClassName);
	}

	CachedActorClassName = NAME_None;
	ComponentBaseClass = nullptr;
}

void FInlineComponentPropsModule::CustomizeDetailsAActor(IDetailLayoutBuilder& DetailBuilder, const FGetSelectedActors& GetSelectedActors)
{
	if (!GetSelectedActors.IsBound())
	{
		return;
	}

    const TArray<TWeakObjectPtr<AActor>>& SelectedActors = GetSelectedActors.Execute();
    if (SelectedActors.IsEmpty() || !ComponentBaseClass)
    {
        return;
    }

    InlineCompPropsUtilities::ExtendedActorDetailsView(DetailBuilder, ComponentBaseClass, SelectedActors);
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FInlineComponentPropsModule, InlineComponentProps)
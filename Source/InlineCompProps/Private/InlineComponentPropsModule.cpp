// Copyright Epic Games, Inc. All Rights Reserved.

#include "InlineComponentPropsModule.h"
#include "Logging/LogMacros.h"
#include "ExtendedActorDetailsView.h"

#define LOCTEXT_NAMESPACE "InlineComponentProps"

DEFINE_LOG_CATEGORY(LogInlineComponentProps);

void FInlineComponentPropsModule::StartupModule()
{
	FPropertyEditorModule& PropEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	PropEditorModule.RegisterCustomClassLayout(
		AActor::StaticClass()->GetFName(),
		FOnGetDetailCustomizationInstance::CreateStatic(&FExtendedActorDetailsView::MakeInstance, TSubclassOf<UActorComponent>(UActorComponent::StaticClass())));
}

void FInlineComponentPropsModule::ShutdownModule()
{
	FPropertyEditorModule& PropEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	PropEditorModule.UnregisterCustomClassLayout(AActor::StaticClass()->GetFName());
}



#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FInlineComponentPropsModule, InlineComponentProps)
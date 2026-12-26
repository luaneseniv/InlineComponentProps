// Copyright (c) 2026 Luan Nguyen (luannguyentz@gmail.com)
// Distribited under the MIT License (MIT)

#pragma once

namespace InlineCompPropsUtilities
{
    void ExtendedActorDetailsView(IDetailLayoutBuilder& DetailBuilder, TSubclassOf<UActorComponent> ComponentBaseClass, const TArray<TWeakObjectPtr<AActor>>& SelectedActors);
}


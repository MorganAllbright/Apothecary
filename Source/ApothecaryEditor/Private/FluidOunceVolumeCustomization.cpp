#include "FluidOunceVolumeCustomization.h"
#include "DetailWidgetRow.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"
#include "Styling/AppStyle.h"

TSharedRef<IPropertyTypeCustomization> FFluidOunceVolumeCustomization::MakeInstance()
{
	return MakeShareable(new FFluidOunceVolumeCustomization());
}

void FFluidOunceVolumeCustomization::CustomizeHeader(
	TSharedRef<IPropertyHandle> PropertyHandle,
	FDetailWidgetRow& HeaderRow,
	IPropertyTypeCustomizationUtils& CustomizationUtils)
{
	TSharedPtr<IPropertyHandle> ValueHandle = PropertyHandle->GetChildHandle(TEXT("Value"));

	HeaderRow
		.NameContent()
		[
			PropertyHandle->CreatePropertyNameWidget()
		]
		.ValueContent()
		.MinDesiredWidth(125.0f)
		[
			SNew(STextBlock)
				.Font(FAppStyle::GetFontStyle("PropertyWindow.NormalFont"))
				.Text_Lambda([ValueHandle]() -> FText
					{
						float FlOz = 0.0f;
						if (ValueHandle.IsValid() && ValueHandle->GetValue(FlOz) == FPropertyAccess::Success)
						{
							if (FlOz >= 128.0f)
							{
								float Gallons = FlOz / 128.0f;
								return FText::Format(
									NSLOCTEXT("ApothecaryEditor", "VolumeGalFmt", "{0} gal"),
									FText::AsNumber(Gallons, &FNumberFormattingOptions().SetMaximumFractionalDigits(2))
								);
							}

							return FText::Format(
								NSLOCTEXT("ApothecaryEditor", "VolumeFlOzFmt", "{0} fl oz"),
								FText::AsNumber(FlOz, &FNumberFormattingOptions().SetMaximumFractionalDigits(2))
							);
						}
						return FText::FromString(TEXT("0 fl oz"));
					})
		];

}

void FFluidOunceVolumeCustomization::CustomizeChildren(
	TSharedRef<IPropertyHandle> PropertyHandle,
	IDetailChildrenBuilder& ChildBuilder,
	IPropertyTypeCustomizationUtils& CustomizationUtils)
{
	// Intentionally empty so the struct stays collapsed on a single row
}

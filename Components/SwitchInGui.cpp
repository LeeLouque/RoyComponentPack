//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "helpers/GmpiPluginEditor.h"
#include "Extensions/PinCount.h"
using namespace gmpi;
using namespace gmpi::editor;
//==================================================================
template<typename object_t>
class SwitchInGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	SwitchInGuiType(void)
		: _autoPinCount(0)
		, pinInputValues(0)
	{}
	//--------------------------------------------------------------
	~SwitchInGuiType(void) {
		if (pinInputValues != 0)
			delete[] pinInputValues;
	}
	//--------------------------------------------------------------
	ReturnCode initialize() override {
		if (!editorHost.isNull()) {
			synthedit::PinInformation pinInfo(editorHost);

			_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

			if (_autoPinCount > 0) {
				pinInputValues = new PinType[_autoPinCount];

				for (int i = 0; i < _autoPinCount; i++) {
					init(pinInputValues[i]);
				}

				setPinsHost(editorHost.get());
			}
		}

		return ReturnCode::Ok;
	}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t pinIndex, int32_t voice) override {
		const int choice = std::max(0, std::min(_autoPinCount - 1, pinChoice.value));

		if (pinIndex == 0) {
			if (_autoPinCount > 0) {
				pinInputValues[choice] = pinOutputValue.value;
			}
		}
		else if (pinIndex == 1) {
			if (_autoPinCount > 0) {
				pinOutputValue = pinInputValues[choice].value;
			}
		}
		else if (_autoPinCount > 0 && pinIndex >= _fixedPinCount) {
			const int currentPinId = choice + _fixedPinCount;

			if (pinIndex == currentPinId) {
				pinOutputValue = pinInputValues[choice].value;
			}
		}

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	typedef Pin<object_t> PinType;

	PinType          pinOutputValue;
	Pin<int>         pinChoice;
	PinType*         pinInputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 2;
};
//==================================================================
typedef SwitchInGuiType<float>        SwitchInGuiFloat32;
typedef SwitchInGuiType<double>       SwitchInGuiFloat64;
typedef SwitchInGuiType<int32_t>      SwitchInGuiInt32;
typedef SwitchInGuiType<bool>         SwitchInGuiBool;
typedef SwitchInGuiType<std::string>  SwitchInGuiString;
typedef SwitchInGuiType<Blob>         SwitchInGuiBlob;
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<SwitchInGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(GuiFloat32)" name="Roy Switch In(Float32)" category="RoyTech Components/Switches/Gui Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <GUI>
	<Pin name="Output" datatype="float" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="float" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<SwitchInGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(GuiFloat64)" name="Roy Switch In(Float64)" category="RoyTech Components/Switches/Gui Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <GUI>
	<Pin name="Output" datatype="double" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="double" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<SwitchInGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(GuiInt32)" name="Roy Switch In(Int32)" category="RoyTech Components/Switches/Gui Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <GUI>
	<Pin name="Output" datatype="int" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="int" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<SwitchInGuiBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(GuiBool)" name="Roy Switch In(Bool)" category="RoyTech Components/Switches/Gui Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <GUI>
	<Pin name="Output" datatype="bool" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="bool" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<SwitchInGuiString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(GuiString)" name="Roy Switch In(String)" category="RoyTech Components/Switches/Gui Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <GUI>
	<Pin name="Output" datatype="string" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="string" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<SwitchInGuiBlob>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchIn(GuiBlob)" name="Roy Switch In(Blob)" category="RoyTech Components/Switches/Gui Switch(In)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_in.html">
  <GUI>
	<Pin name="Output" datatype="blob" direction="out"/>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Input" datatype="blob" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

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
class SwitchOutGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	SwitchOutGuiType(void)
		: _autoPinCount(0)
		, pinOutputValues(0)
		, _currentChoice(-1)
	{}
	//--------------------------------------------------------------
	~SwitchOutGuiType(void) {
		if (pinOutputValues != 0)
			delete[] pinOutputValues;
	}
	//--------------------------------------------------------------
	ReturnCode initialize() override {
		if (!editorHost.isNull()) {
			synthedit::PinInformation pinInfo(editorHost);

			_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

			if (_autoPinCount > 0) {
				pinOutputValues = new PinType[_autoPinCount];

				for (int i = 0; i < _autoPinCount; i++) {
					init(pinOutputValues[i]);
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
			if (_autoPinCount > 0 && _currentChoice != choice) {
				if (pinUseDefault.value) {
					if (_currentChoice >= 0 && _currentChoice < _autoPinCount) {
						pinOutputValues[_currentChoice] = pinDefaultValue.value;
					}
				}

				pinOutputValues[choice] = pinInputValue.value;
				_currentChoice = choice;
			}
		}
		else if (pinIndex == 1) {
			if (_autoPinCount > 0) {
				if (_currentChoice >= 0 && _currentChoice < _autoPinCount) {
					pinOutputValues[_currentChoice] = pinInputValue.value;
				}
			}
		}
		else if (pinIndex == 2 || pinIndex == 3) {
			if (pinUseDefault.value && _autoPinCount > 0) {
				for (int i = 0; i < _autoPinCount; i++) {
					if (i != _currentChoice) {
						pinOutputValues[i] = pinDefaultValue.value;
					}
				}
			}
		}
		else if (_autoPinCount > 0 && pinIndex >= _fixedPinCount) {
			const int currentPinId = choice + _fixedPinCount;

			if (pinIndex == currentPinId) {
				pinInputValue = pinOutputValues[choice].value;
			}
		}

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	typedef Pin<object_t> PinType;

	Pin<int>          pinChoice;
	PinType           pinInputValue;
	Pin<bool>         pinUseDefault;
	PinType           pinDefaultValue;
	PinType          *pinOutputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 4;
	int              _currentChoice;
};
//==================================================================
typedef SwitchOutGuiType<float>        SwitchOutGuiFloat32;
typedef SwitchOutGuiType<double>       SwitchOutGuiFloat64;
typedef SwitchOutGuiType<int32_t>      SwitchOutGuiInt32;
typedef SwitchOutGuiType<bool>         SwitchOutGuiBool;
typedef SwitchOutGuiType<std::string>  SwitchOutGuiString;
typedef SwitchOutGuiType<Blob>         SwitchOutGuiBlob;
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<SwitchOutGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(GuiFloat32)" name="Roy Switch Out(Float32)" category="RoyTech Components/Switches/Gui Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <GUI>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="float" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="float" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="float" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<SwitchOutGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(GuiFloat64)" name="Roy Switch Out(Float64)" category="RoyTech Components/Switches/Gui Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <GUI>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="double" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="double" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="double" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<SwitchOutGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(GuiInt32)" name="Roy Switch Out(Int32)" category="RoyTech Components/Switches/Gui Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <GUI>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="int" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="int" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="int" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<SwitchOutGuiBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(GuiBool)" name="Roy Switch Out(Bool)" category="RoyTech Components/Switches/Gui Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <GUI>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="bool" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="bool" direction="in" default="0"/>
	<Pin name="Spare Output" datatype="bool" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<SwitchOutGuiString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(GuiString)" name="Roy Switch Out(String)" category="RoyTech Components/Switches/Gui Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <GUI>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="string" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="string" direction="in" default=""/>
	<Pin name="Spare Output" datatype="string" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<SwitchOutGuiBlob>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoySwitchOut(GuiBlob)" name="Roy Switch Out(Blob)" category="RoyTech Components/Switches/Gui Switch(Out)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_switches_out.html">
  <GUI>
	<Pin name="Choice" datatype="int" direction="in" default="0"/>
	<Pin name="Input" datatype="blob" direction="in"/>
	<Pin name="Use Default" datatype="bool" direction="in" default="1"/>
	<Pin name="Default Value" datatype="blob" direction="in"/>
	<Pin name="Spare Output" datatype="blob" direction="out" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

//==================================================================
// MIT License
// Copyright 2026 Lee Louque.
//==================================================================
#include "helpers/GmpiPluginEditor.h"
using namespace gmpi;
using namespace gmpi::editor;
//------------------------------------------------------------------
template<typename object_t>
class LogicValueTriggerGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	LogicValueTriggerGuiType(void)
		: _triggerState1(false)
		, _triggerState2(false)
	{}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 2) {
			if (pinInvertTrigger.value) {
				_triggerState1 = pinTrigger1.value == false;
				_triggerState2 = pinTrigger2.value == false;
			}
			else {
				_triggerState1 = pinTrigger1.value == true;
				_triggerState2 = pinTrigger2.value == true;
			}
		}
		else if (PinIndex == 3 || PinIndex == 4) {
			const bool triggerState1Old = _triggerState1;
			const bool triggerState2Old = _triggerState2;

			if (pinInvertTrigger.value) {
				_triggerState1 = pinTrigger1.value == false;
				_triggerState2 = pinTrigger2.value == false;
			}
			else {
				_triggerState1 = pinTrigger1.value == true;
				_triggerState2 = pinTrigger2.value == true;
			}

			if ((_triggerState1 && !triggerState1Old) ||
				(_triggerState2 && !triggerState2Old)) {
				pinValue = pinValueToTrigger.value;
			}
		}

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinValue;
	Pin<object_t>  pinValueToTrigger;
	Pin<bool>      pinInvertTrigger;
	Pin<bool>      pinTrigger1;
	Pin<bool>      pinTrigger2;

	bool           _triggerState1;
	bool           _triggerState2;
};
//------------------------------------------------------------------
typedef LogicValueTriggerGuiType<float>       LogicValueTriggerGuiFloat32;
typedef LogicValueTriggerGuiType<double>      LogicValueTriggerGuiFloat64;
typedef LogicValueTriggerGuiType<int32_t>     LogicValueTriggerGuiInt32;
typedef LogicValueTriggerGuiType<bool>        LogicValueTriggerGuiBool;
typedef LogicValueTriggerGuiType<std::string> LogicValueTriggerGuiString;
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<LogicValueTriggerGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyValueTrigger(GuiFloat32)" name="Roy Value Trigger(Float32)" category="RoyTech Components/Logic/Value Trigger(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_value_trigger.html">
  <GUI>
	<Pin name="Value Out" datatype="float" direction="in"/>
	<Pin name="Value To Trigger" datatype="float" direction="in" default="0"/>
	<Pin name="Invert Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<LogicValueTriggerGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyValueTrigger(GuiFloat64)" name="Roy Value Trigger(Float64)" category="RoyTech Components/Logic/Value Trigger(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_value_trigger.html">
  <GUI>
	<Pin name="Value Out" datatype="double" direction="in"/>
	<Pin name="Value To Trigger" datatype="double" direction="in" default="0"/>
	<Pin name="Invert Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<LogicValueTriggerGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyValueTrigger(GuiInt32)" name="Roy Value Trigger(Int32)" category="RoyTech Components/Logic/Value Trigger(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_value_trigger.html">
  <GUI>
	<Pin name="Value Out" datatype="int" direction="in"/>
	<Pin name="Value To Trigger" datatype="int" direction="in" default="0"/>
	<Pin name="Invert Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<LogicValueTriggerGuiBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyValueTrigger(GuiBool)" name="Roy Value Trigger(Bool)" category="RoyTech Components/Logic/Value Trigger(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_value_trigger.html">
  <GUI>
	<Pin name="Value Out" datatype="bool" direction="in"/>
	<Pin name="Value To Trigger" datatype="bool" direction="in" default="0"/>
	<Pin name="Invert Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<LogicValueTriggerGuiString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyValueTrigger(GuiString)" name="Roy Value Trigger(String)" category="RoyTech Components/Logic/Value Trigger(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_value_trigger.html">
  <GUI>
	<Pin name="Value Out" datatype="string" direction="in"/>
	<Pin name="Value To Trigger" datatype="string" direction="in" default=""/>
	<Pin name="Invert Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="in"/>
	<Pin name="Trigger" datatype="bool" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

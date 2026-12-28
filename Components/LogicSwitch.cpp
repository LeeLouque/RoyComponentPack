//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class LogicSwitchVolts final : public Processor {
public:
	//==============================================================
	LogicSwitchVolts(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		bool streaming = pinResultIn.isStreaming();

		if (streaming) {
			setSubProcess(&LogicSwitchVolts::subProcessAll);
		}
		else {
			if (pinResultIn.getValue() > 0.1f) {
				streaming = pinTrueValue.isStreaming();
				setSubProcess(&LogicSwitchVolts::subProcessTrue);
			}
			else {
				streaming = pinFalseValue.isStreaming();
				setSubProcess(&LogicSwitchVolts::subProcessFalse);
			}
		}

		pinValueOut.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcessTrue(int sampleFrames) {
		const float* input = getBuffer(pinTrueValue);
		float* output = getBuffer(pinValueOut);

		std::memcpy(output, input, sampleFrames * sizeof(float));
	}
	//--------------------------------------------------------------
	void subProcessFalse(int sampleFrames) {
		const float* input = getBuffer(pinFalseValue);
		float* output = getBuffer(pinValueOut);

		std::memcpy(output, input, sampleFrames * sizeof(float));
	}
	//--------------------------------------------------------------
	void subProcessAll(int sampleFrames) {
		const float* gate = getBuffer(pinResultIn);
		const float* inputT = getBuffer(pinTrueValue);
		const float* inputF = getBuffer(pinFalseValue);
		float* __restrict output = getBuffer(pinValueOut);
		const float threshold = 0.1f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			gate[0] >= threshold ? output[0] = inputT[0] : output[0] = inputF[0];
			gate[1] >= threshold ? output[1] = inputT[1] : output[1] = inputF[1];
			gate[2] >= threshold ? output[2] = inputT[2] : output[2] = inputF[2];
			gate[3] >= threshold ? output[3] = inputT[3] : output[3] = inputF[3];

			gate += 4;
			inputT += 4;
			inputF += 4;
			output += 4;
		}

		while (--remain >= 0) {
			*gate >= threshold ? *output = *inputT : *output = *inputF;

			++gate;
			++inputT;
			++inputF;
			++output;
		}
	}
	//==============================================================
private:
	AudioInPin  pinResultIn;
	AudioInPin  pinTrueValue;
	AudioInPin  pinFalseValue;
	AudioOutPin pinValueOut;
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<LogicSwitchVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(DspVolts)" name="Roy Logic Switch(Volts)" category="RoyTech Components/Logic/Logic Switch(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <Audio>
	<Pin name="Result In" datatype="float" rate="audio" direction="in"/>
	<Pin name="True Value" datatype="float" rate="audio" direction="in" default="0.1"/>
	<Pin name="False Value" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Value Out" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class LogicSwitchInDspType : public Processor {
public:
	//==============================================================
	LogicSwitchInDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		if (pinResultIn.isUpdated() ||
			pinTrueValue.isUpdated() ||
			pinFalseValue.isUpdated()) {

			if (pinResultIn) {
				pinValueOut = pinTrueValue;
			}
			else {
				if (pinUseFalseValue)
					pinValueOut = pinFalseValue;
			}
		}
	}
	//==============================================================
private:
	BoolInPin                                pinResultIn;
	ControlPin<object_t, PinDirection::In>   pinTrueValue;
	ControlPin<object_t, PinDirection::In>   pinFalseValue;
	BoolInPin                                pinUseFalseValue;
	ControlPin<object_t, PinDirection::Out>  pinValueOut;
};
//------------------------------------------------------------------
typedef LogicSwitchInDspType<float>       LogicSwitchInDspFloat32;
typedef LogicSwitchInDspType<double>      LogicSwitchInDspFloat64;
typedef LogicSwitchInDspType<int32_t>     LogicSwitchInDspInt32;
typedef LogicSwitchInDspType<bool>        LogicSwitchInDspBool;
typedef LogicSwitchInDspType<std::string> LogicSwitchInDspString;
typedef LogicSwitchInDspType<Blob>        LogicSwitchInDspBlob;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<LogicSwitchInDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(DspFloat32)" name="Roy Logic Switch(Float32)" category="RoyTech Components/Logic/Logic Switch(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <Audio>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="float" direction="in" default="1.0"/>
	<Pin name="False Value" datatype="float" direction="in" default="0"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Value Out" datatype="float" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<LogicSwitchInDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(DspFloat64)" name="Roy Logic Switch(Float64)" category="RoyTech Components/Logic/Logic Switch(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <Audio>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="double" direction="in" default="1.0"/>
	<Pin name="False Value" datatype="double" direction="in" default="0"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Value Out" datatype="double" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<LogicSwitchInDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(DspInt32)" name="Roy Logic Switch(Int32)" category="RoyTech Components/Logic/Logic Switch(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <Audio>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="int" direction="in" default="1.0"/>
	<Pin name="False Value" datatype="int" direction="in" default="0"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Value Out" datatype="int" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<LogicSwitchInDspBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(DspBool)" name="Roy Logic Switch(Bool)" category="RoyTech Components/Logic/Logic Switch(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <Audio>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="bool" direction="in" default="1.0"/>
	<Pin name="False Value" datatype="bool" direction="in" default="0"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Value Out" datatype="bool" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<LogicSwitchInDspString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(DspString)" name="Roy Logic Switch(String)" category="RoyTech Components/Logic/Logic Switch(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <Audio>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="string" direction="in" default=""/>
	<Pin name="False Value" datatype="string" direction="in" default=""/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Value Out" datatype="string" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<LogicSwitchInDspBlob>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(DspBlob)" name="Roy Logic Switch(Blob)" category="RoyTech Components/Logic/Logic Switch(Dsp)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <Audio>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="blob" direction="in"/>
	<Pin name="False Value" datatype="blob" direction="in"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Value Out" datatype="blob" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
#include "helpers/GmpiPluginEditor.h"

using namespace gmpi::editor;
//------------------------------------------------------------------
template<typename object_t>
class LogicSwitchInGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	LogicSwitchInGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0 || PinIndex == 1 || PinIndex == 2) {
			if (pinResultIn.value) {
				pinValueOut = pinTrueValue.value;
			}
			else {
				if (pinUseFalseValue.value) {
					pinValueOut = pinFalseValue.value;
				}
			}
		}
		else if (PinIndex == 5 && pinBiDirectional.value) {
			if (pinResultIn.value)
				pinTrueValue = pinValueOut.value;
			else
				pinFalseValue = pinValueOut.value;
		}

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<bool>      pinResultIn;
	Pin<object_t>  pinTrueValue;
	Pin<object_t>  pinFalseValue;
	Pin<bool>      pinUseFalseValue;
	Pin<bool>      pinBiDirectional;
	Pin<object_t>  pinValueOut;
};
//------------------------------------------------------------------
typedef LogicSwitchInGuiType<float>       LogicSwitchInGuiFloat32;
typedef LogicSwitchInGuiType<double>      LogicSwitchInGuiFloat64;
typedef LogicSwitchInGuiType<int32_t>     LogicSwitchInGuiInt32;
typedef LogicSwitchInGuiType<bool>        LogicSwitchInGuiBool;
typedef LogicSwitchInGuiType<std::string> LogicSwitchInGuiString;
typedef LogicSwitchInGuiType<Blob>        LogicSwitchInGuiBlob;
//------------------------------------------------------------------
namespace
{
	auto r8 = Register<LogicSwitchInGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(GuiFloat32)" name="Roy Logic Switch(Float32)" category="RoyTech Components/Logic/Logic Switch(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <GUI>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="float" direction="in" default="1.0"/>
	<Pin name="False Value" datatype="float" direction="in" default="0"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Bi-directional" datatype="bool" direction="in" default="0" noAutomation="true"/>
	<Pin name="Value Out" datatype="float" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r9 = Register<LogicSwitchInGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(GuiFloat64)" name="Roy Logic Switch(Float64)" category="RoyTech Components/Logic/Logic Switch(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <GUI>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="double" direction="in" default="1.0"/>
	<Pin name="False Value" datatype="double" direction="in" default="0"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Bi-directional" datatype="bool" direction="in" default="0" noAutomation="true"/>
	<Pin name="Value Out" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r10 = Register<LogicSwitchInGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(GuiInt32)" name="Roy Logic Switch(Int32)" category="RoyTech Components/Logic/Logic Switch(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <GUI>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="int" direction="in" default="1.0"/>
	<Pin name="False Value" datatype="int" direction="in" default="0"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Bi-directional" datatype="bool" direction="in" default="0" noAutomation="true"/>
	<Pin name="Value Out" datatype="int" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r11 = Register<LogicSwitchInGuiBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(GuiBool)" name="Roy Logic Switch(Bool)" category="RoyTech Components/Logic/Logic Switch(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <GUI>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="bool" direction="in" default="1.0"/>
	<Pin name="False Value" datatype="bool" direction="in" default="0"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Bi-directional" datatype="bool" direction="in" default="0" noAutomation="true"/>
	<Pin name="Value Out" datatype="bool" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r12 = Register<LogicSwitchInGuiString>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(GuiString)" name="Roy Logic Switch(String)" category="RoyTech Components/Logic/Logic Switch(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <GUI>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="string" direction="in" default=""/>
	<Pin name="False Value" datatype="string" direction="in" default=""/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Bi-directional" datatype="bool" direction="in" default="0" noAutomation="true"/>
	<Pin name="Value Out" datatype="string" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r13 = Register<LogicSwitchInGuiBlob>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicSwitchIn(GuiBlob)" name="Roy Logic Switch(Blob)" category="RoyTech Components/Logic/Logic Switch(Gui)"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_switch_in.html">
  <GUI>
	<Pin name="Result In" datatype="bool" direction="in"/>
	<Pin name="True Value" datatype="blob" direction="in"/>
	<Pin name="False Value" datatype="blob" direction="in"/>
	<Pin name="Use False Value" datatype="bool" direction="in" default="1" noAutomation="true"/>
	<Pin name="Bi-directional" datatype="bool" direction="in" default="0" noAutomation="true"/>
	<Pin name="Value Out" datatype="blob" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

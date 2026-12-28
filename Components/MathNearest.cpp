//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathNearestVolts final : public Processor {
public:
	//==============================================================
	MathNearestVolts(void) {
		setSubProcess(&MathNearestVolts::subProcess);
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		const bool streaming = pinInput.isStreaming();

		pinOutput.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		const float* input = getBuffer(pinInput);
		float* __restrict output = getBuffer(pinOutput);
		const float ten = 10.0f;
		const float tenth = 0.1f;
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			output[0] = std::round(input[0] * ten) * tenth;
			output[1] = std::round(input[1] * ten) * tenth;
			output[2] = std::round(input[2] * ten) * tenth;
			output[3] = std::round(input[3] * ten) * tenth;

			output += 4;
			input += 4;
		}

		while (--remain >= 0) {
			*output++ = std::round(*input++ * ten) * tenth;
		}
	}
	//==============================================================
private:
	AudioInPin  pinInput;
	AudioOutPin pinOutput;
	//==============================================================
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<MathNearestVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathNearest(DspVolts)" name="Roy Nearest(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_nearest.html">
  <Audio>
	<Pin name="Input" datatype="float" rate="audio" direction="in" default="0"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathNearestDspType : public Processor {
public:
	//==============================================================
	MathNearestDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = std::round(pinInput);
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInput;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathNearestDspType<float>   MathNearestDspFloat32;
typedef MathNearestDspType<double>  MathNearestDspFloat64;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathNearestDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathNearest(DspFloat32)" name="Roy Nearest(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_nearest.html">
  <Audio>
	<Pin name="Input" datatype="float" direction="in" default="0"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<MathNearestDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathNearest(DspFloat64)" name="Roy Nearest(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_nearest.html">
  <Audio>
	<Pin name="Input" datatype="double" direction="in" default="0"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
#include "helpers/GmpiPluginEditor.h"
#include "Extensions/PinCount.h"

using namespace gmpi::editor;
//------------------------------------------------------------------
template<typename object_t>
class MathNearestGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathNearestGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0)
			pinOutput = std::round(pinInput.value);
		else if (PinIndex == 1)
			pinInput = std::round(pinOutput.value);

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInput;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathNearestGuiType<float>  MathNearestGuiFloat32;
typedef MathNearestGuiType<double> MathNearestGuiFloat64;
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathNearestGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathNearest(GuiFloat32)" name="Roy Nearest(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_nearest.html">
  <GUI>
	<Pin name="Input" datatype="float" direction="in" default="0"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathNearestGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathNearest(GuiFloat64)" name="Roy Nearest(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_nearest.html">
  <GUI>
	<Pin name="Input" datatype="double" direction="in" default="0"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

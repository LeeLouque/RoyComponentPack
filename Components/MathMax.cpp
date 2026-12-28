//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathMaxVolts final : public Processor {
public:
	//==============================================================
	MathMaxVolts(void) {
		setSubProcess(&MathMaxVolts::subProcess);
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		const bool streaming = pinInputA.isStreaming() || pinInputB.isStreaming();

		pinOutput.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcess(int sampleFrames) {
		const float* inputA = getBuffer(pinInputA);
		const float* inputB = getBuffer(pinInputB);
		float* __restrict output = getBuffer(pinOutput);
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			output[0] = std::max(inputA[0], inputB[0]);
			output[1] = std::max(inputA[1], inputB[1]);
			output[2] = std::max(inputA[2], inputB[2]);
			output[3] = std::max(inputA[3], inputB[3]);

			output += 4;
			inputA += 4;
			inputB += 4;
		}

		while (--remain >= 0) {
			*output++ = std::max(*inputA++, *inputB++);
		}
	}
	//==============================================================
private:
	AudioOutPin pinOutput;
	AudioInPin  pinInputA;
	AudioInPin  pinInputB;
	//==============================================================
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<MathMaxVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMax(DspVolts)" name="Roy Max(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_max.html">
  <Audio>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
	<Pin name="InputA" datatype="float" rate="audio" direction="in"/>
	<Pin name="InputB" datatype="float" rate="audio" direction="in"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathMaxDspType : public Processor {
public:
	//==============================================================
	MathMaxDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = std::max(pinInputA, pinInputB);
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::Out>  pinOutput;
	ControlPin<object_t, PinDirection::In>   pinInputA;
	ControlPin<object_t, PinDirection::In>   pinInputB;
};
//------------------------------------------------------------------
typedef MathMaxDspType<float>   MathMaxDspFloat32;
typedef MathMaxDspType<double>  MathMaxDspFloat64;
typedef MathMaxDspType<int32_t> MathMaxDspInt32;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathMaxDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMax(DspFloat32)" name="Roy Max(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_max.html">
  <Audio>
	<Pin name="Output" datatype="float" direction="out"/>
	<Pin name="InputA" datatype="float" direction="in"/>
	<Pin name="InputB" datatype="float" direction="in"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<MathMaxDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMax(DspFloa64)" name="Roy Max(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_max.html">
  <Audio>
	<Pin name="Output" datatype="double" direction="out"/>
	<Pin name="InputA" datatype="double" direction="in"/>
	<Pin name="InputB" datatype="double" direction="in"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathMaxDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMax(DspInt32)" name="Roy Max(Int32)" category="RoyTech Components/Math/Dsp Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_max.html">
  <Audio>
	<Pin name="Output" datatype="int" direction="out"/>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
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
class MathMaxGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathMaxGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0)
			pinInputA = std::max(pinOutput.value, pinInputB.value);
		else if (PinIndex == 1 || PinIndex == 2)
			pinOutput = std::max(pinInputA.value, pinInputB.value);

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinOutput;
	Pin<object_t>  pinInputA;
	Pin<object_t>  pinInputB;
};
//------------------------------------------------------------------
typedef MathMaxGuiType<float>   MathMaxGuiFloat32;
typedef MathMaxGuiType<double>  MathMaxGuiFloat64;
typedef MathMaxGuiType<int32_t> MathMaxGuiInt32;
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathMaxGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMax(GuiFloat32)" name="Roy Max(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_max.html">
  <GUI>	
	<Pin name="Output" datatype="float" direction="out"/>
	<Pin name="InputA" datatype="float" direction="in"/>
	<Pin name="InputB" datatype="float" direction="in"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<MathMaxGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMax(GuiFloat64)" name="Roy Max(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_max.html">
  <GUI>	
	<Pin name="Output" datatype="double" direction="out"/>
	<Pin name="InputA" datatype="double" direction="in"/>
	<Pin name="InputB" datatype="double" direction="in"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<MathMaxGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMax(GuiInt32)" name="Roy Max(Int32)" category="RoyTech Components/Math/Gui Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_max.html">
  <GUI>
	<Pin name="Output" datatype="int" direction="out"/>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

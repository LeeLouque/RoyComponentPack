//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathMinVolts final : public Processor {
public:
	//==============================================================
	MathMinVolts(void) {
		setSubProcess(&MathMinVolts::subProcess);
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
			output[0] = std::min(inputA[0], inputB[0]);
			output[1] = std::min(inputA[1], inputB[1]);
			output[2] = std::min(inputA[2], inputB[2]);
			output[3] = std::min(inputA[3], inputB[3]);

			output += 4;
			inputA += 4;
			inputB += 4;
		}

		while (--remain >= 0) {
			*output++ = std::min(*inputA++, *inputB++);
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
	auto r1 = Register<MathMinVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMin(DspVolts)" name="Roy Min(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_min.html">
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
class MathMinDspType : public Processor {
public:
	//==============================================================
	MathMinDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = std::min(pinInputA, pinInputB);
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::Out>  pinOutput;
	ControlPin<object_t, PinDirection::In>   pinInputA;
	ControlPin<object_t, PinDirection::In>   pinInputB;
};
//------------------------------------------------------------------
typedef MathMinDspType<float>   MathMinDspFloat32;
typedef MathMinDspType<double>  MathMinDspFloat64;
typedef MathMinDspType<int32_t> MathMinDspInt32;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathMinDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMin(DspFloat32)" name="Roy Min(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_min.html">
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
	auto r3 = Register<MathMinDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMin(DspFloat64)" name="Roy Min(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_min.html">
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
	auto r4 = Register<MathMinDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMin(DspInt32)" name="Roy Min(Int32)" category="RoyTech Components/Math/Dsp Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_min.html">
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
class MathMinGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathMinGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0)
			pinInputA = std::min(pinOutput.value, pinInputB.value);
		else if (PinIndex == 1 || PinIndex == 2)
			pinOutput = std::min(pinInputA.value, pinInputB.value);

		return ReturnCode::Ok;
	}
	//==============================================================
private:	
	Pin<object_t>  pinOutput;
	Pin<object_t>  pinInputA;
	Pin<object_t>  pinInputB;
};
//------------------------------------------------------------------
typedef MathMinGuiType<float>   MathMinGuiFloat32;
typedef MathMinGuiType<double>  MathMinGuiFloat64;
typedef MathMinGuiType<int32_t> MathMinGuiInt32;
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathMinGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMin(GuiFloat32)" name="Roy Min(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_min.html">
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
	auto r6 = Register<MathMinGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMin(GuiFloat64)" name="Roy Min(Floa64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_min.html">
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
	auto r7 = Register<MathMinGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathMin(GuiInt32)" name="Roy Min(Int32)" category="RoyTech Components/Math/Gui Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_min.html">
  <GUI>
	<Pin name="Output" datatype="int" direction="out"/>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

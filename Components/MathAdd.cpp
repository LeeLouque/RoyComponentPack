//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;
//==================================================================
class MathAddVolts final : public Processor {
public:
	//==============================================================
	MathAddVolts(void) {
		setSubProcess(&MathAddVolts::subProcess);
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
			output[0] = inputA[0] + inputB[0];
			output[1] = inputA[1] + inputB[1];
			output[2] = inputA[2] + inputB[2];
			output[3] = inputA[3] + inputB[3];

			output += 4;
			inputA += 4;
			inputB += 4;
		}

		while (--remain >= 0) {
			*output++ = *inputA++ + *inputB++;
		}
	}
	//==============================================================
private:
	AudioInPin  pinInputA;
	AudioInPin  pinInputB;
	AudioOutPin pinOutput;
	//==============================================================
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<MathAddVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathAdd(DspVolts)" name="Roy Add(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_add.html">
  <Audio>
	<Pin name="InputA" datatype="float" rate="audio" direction="in"/>
	<Pin name="InputB" datatype="float" rate="audio" direction="in"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathAddDspType : public Processor {
public:
	//==============================================================
	MathAddDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = pinInputA + pinInputB;
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInputA;
	ControlPin<object_t, PinDirection::In>   pinInputB;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathAddDspType<float>   MathAddDspFloat32;
typedef MathAddDspType<double>  MathAddDspFloat64;
typedef MathAddDspType<int32_t> MathAddDspInt32;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathAddDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathAdd(DspFloat32)" name="Roy Add(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_add.html">
  <Audio>
	<Pin name="InputA" datatype="float" direction="in"/>
	<Pin name="InputB" datatype="float" direction="in"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<MathAddDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathAdd(DspFloat64)" name="Roy Add(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_add.html">
  <Audio>
	<Pin name="InputA" datatype="double" direction="in"/>
	<Pin name="InputB" datatype="double" direction="in"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathAddDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathAdd(DspInt32)" name="Roy Add(Int32)" category="RoyTech Components/Math/Dsp Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_add.html">
  <Audio>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
#include "helpers/GmpiPluginEditor.h"

using namespace gmpi::editor;
//------------------------------------------------------------------
template<typename object_t>
class MathAddGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathAddGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0 || PinIndex == 1)
			pinOutput = pinInputA.value + pinInputB.value;
		else if (PinIndex == 2) {
			pinInputA = pinOutput.value - pinInputB.value;
		}

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInputA;
	Pin<object_t>  pinInputB;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathAddGuiType<float>   MathAddGuiFloat32;
typedef MathAddGuiType<double>  MathAddGuiFloat64;
typedef MathAddGuiType<int32_t> MathAddGuiInt32;
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathAddGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathAdd(GuiFloat32)" name="Roy Add(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_add.html">
  <GUI>
	<Pin name="InputA" datatype="float" direction="in"/>
	<Pin name="InputB" datatype="float" direction="in"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<MathAddGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathAdd(GuiFloat64)" name="Roy Add(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_add.html">
  <GUI>
	<Pin name="InputA" datatype="double" direction="in"/>
	<Pin name="InputB" datatype="double" direction="in"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<MathAddGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathAdd(GuiInt32)" name="Roy Add(Int32)" category="RoyTech Components/Math/Gui Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_add.html">
  <GUI>
	<Pin name="InputA" datatype="int" direction="in"/>
	<Pin name="InputB" datatype="int" direction="in"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

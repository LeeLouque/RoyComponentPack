//==================================================================
// MIT License
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
using namespace gmpi;

static inline float Invert(const float val) { return -val; }
static inline double Invert(const double val) { return -val; }
static inline int Invert(const int val) { return -val; }
static inline bool Invert(const bool val) { return val == true ? false : true; }
//==================================================================
class MathInvertVolts final : public Processor {
public:
	//==============================================================
	MathInvertVolts(void) {
		setSubProcess(&MathInvertVolts::subProcess);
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
		int count = sampleFrames >> 2;
		int remain = sampleFrames & 3;

		while (--count >= 0) {
			output[0] = -input[0];
			output[1] = -input[1];
			output[2] = -input[2];
			output[3] = -input[3];

			output += 4;
			input += 4;
		}

		while (--remain >= 0) {
			*output++ = -(*input++);
		}
	}
	//==============================================================
private:
	AudioInPin  pinInput;
	AudioOutPin pinOutput;
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<MathInvertVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(DspVolts)" name="Roy Invert(Volts)" category="RoyTech Components/Math/Dsp Volts"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <Audio>
	<Pin name="Input" datatype="float" rate="audio" direction="in"/>
	<Pin name="Output" datatype="float" rate="audio" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
template<typename object_t>
class MathInvertDspType : public Processor {
public:
	//==============================================================
	MathInvertDspType(void) {}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		pinOutput = Invert(pinInput);
	}
	//==============================================================
private:
	ControlPin<object_t, PinDirection::In>   pinInput;
	ControlPin<object_t, PinDirection::Out>  pinOutput;
};
//------------------------------------------------------------------
typedef MathInvertDspType<float>   MathInvertDspFloat32;
typedef MathInvertDspType<double>  MathInvertDspFloat64;
typedef MathInvertDspType<int32_t> MathInvertDspInt32;
typedef MathInvertDspType<bool>    MathInvertDspBool;
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<MathInvertDspFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(DspFloat32)" name="Roy Invert(Float32)" category="RoyTech Components/Math/Dsp Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <Audio>
	<Pin name="Input" datatype="float" direction="in"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<MathInvertDspFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(DspFloat64)" name="Roy Invert(Float64)" category="RoyTech Components/Math/Dsp Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <Audio>
	<Pin name="Input" datatype="double" direction="in"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r4 = Register<MathInvertDspInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(DspInt32)" name="Roy Invert(Int32)" category="RoyTech Components/Math/Dsp Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <Audio>
	<Pin name="Input" datatype="int" direction="in"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r5 = Register<MathInvertDspBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(DspBool)" name="Roy Invert(Bool)" category="RoyTech Components/Math/Dsp Bool"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <Audio>
	<Pin name="Input" datatype="bool" direction="in"/>
	<Pin name="Output" datatype="bool" direction="out"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
#include "helpers/GmpiPluginEditor.h"

using namespace gmpi::editor;
//------------------------------------------------------------------
template<typename object_t>
class MathInvertGuiType : public PluginEditorNoGui {
public:
	//==============================================================
	MathInvertGuiType(void) {}
	//--------------------------------------------------------------
	ReturnCode notifyPin(int32_t PinIndex, int32_t voice) override {
		if (PinIndex == 0)
			pinOutput = Invert(pinInput.value);
		else if (PinIndex == 1)
			pinInput = Invert(pinOutput.value);

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	Pin<object_t>  pinInput;
	Pin<object_t>  pinOutput;
};
//------------------------------------------------------------------
typedef MathInvertGuiType<float>   MathInvertGuiFloat32;
typedef MathInvertGuiType<double>  MathInvertGuiFloat64;
typedef MathInvertGuiType<int32_t> MathInvertGuiInt32;
typedef MathInvertGuiType<bool>    MathInvertGuiBool;
//------------------------------------------------------------------
namespace
{
	auto r6 = Register<MathInvertGuiFloat32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(GuiFloat32)" name="Roy Invert(Float32)" category="RoyTech Components/Math/Gui Float32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <GUI>
	<Pin name="Input" datatype="float" direction="in"/>
	<Pin name="Output" datatype="float" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r7 = Register<MathInvertGuiFloat64>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(GuiFloat64)" name="Roy Invert(Float64)" category="RoyTech Components/Math/Gui Float64"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <GUI>
	<Pin name="Input" datatype="double" direction="in"/>
	<Pin name="Output" datatype="double" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r8 = Register<MathInvertGuiInt32>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(GuiInt32)" name="Roy Invert(Int32)" category="RoyTech Components/Math/Gui Int32"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <GUI>
	<Pin name="Input" datatype="int" direction="in"/>
	<Pin name="Output" datatype="int" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//------------------------------------------------------------------
namespace
{
	auto r9 = Register<MathInvertGuiBool>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyMathInvert(GuiBool)" name="Roy Invert(Bool)" category="RoyTech Components/Math/Gui Bool"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_math_invert.html">
  <GUI>
	<Pin name="Input" datatype="bool" direction="in"/>
	<Pin name="Output" datatype="bool" direction="out"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================
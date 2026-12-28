//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#include "Core/Processor.h"
#include "Extensions/PinCount.h"
#include "../Common/royCompareLogic.h"
using namespace gmpi;
//==================================================================
class LogicGateVolts final : public Processor {
public:
	//==============================================================
	LogicGateVolts(void)
		: pinInputValues(0)
		, _autoPinCount(0)
	{}
	//--------------------------------------------------------------
	~LogicGateVolts(void) {
		if (pinInputValues != 0)
			delete[] pinInputValues;
	}
	//--------------------------------------------------------------
	gmpi::ReturnCode open(api::IUnknown* phost) override {
		if (Processor::open(phost) == ReturnCode::Ok) {
			if (!host.isNull()) {
				synthedit::PinInformation pinInfo(host);

				_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

				if (_autoPinCount > 0) {
					pinInputValues = new AudioInPin[_autoPinCount];

					for (int i = 0; i < _autoPinCount; i++) {
						init(pinInputValues[i]);
					}
				}
			}

			return ReturnCode::Ok;
		}

		return ReturnCode::Fail;
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		bool streaming = false;

		if (_autoPinCount > 0) {
			for (int i = 0; i < _autoPinCount; i++) {
				if (pinInputValues[i].isStreaming())
					streaming = true;
			}
		}

		if (pinLogicType == roy::LogicType_AND)
			setSubProcess(&LogicGateVolts::subProcessAND);
		else if (pinLogicType == roy::LogicType_OR)
			setSubProcess(&LogicGateVolts::subProcessOR);
		else if (pinLogicType == roy::LogicType_NAND)
			setSubProcess(&LogicGateVolts::subProcessNAND);
		else if (pinLogicType == roy::LogicType_NOR)
			setSubProcess(&LogicGateVolts::subProcessNOR);

		pinOutputValue.setStreaming(streaming);
	}
	//--------------------------------------------------------------
	void subProcessAND(int sampleFrames) {
		float* __restrict output = getBuffer(pinOutputValue);
		const float threshold = 0.1f;
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		bool b;

		if (_autoPinCount > 0) {
			const float* value0 = getBuffer(pinInputValues[0]);
			const float* valueN;

			for (int s = 0; s < sampleFrames; s++) {
				b = *value0 >= threshold;

				for (int i = 1; i < _autoPinCount; i++) {
					valueN = getBuffer(pinInputValues[i]);
					b = valueN[s] >= threshold && b;
				}

				*output++ = b ? valTrue : valFalse;
				++value0;
			}
		}
		else {
			std::memset(output, 0, sampleFrames * sizeof(float));
		}
	}
	//--------------------------------------------------------------
	void subProcessOR(int sampleFrames) {
		float* __restrict output = getBuffer(pinOutputValue);
		const float threshold = 0.1f;
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		bool b;

		if (_autoPinCount > 0) {
			const float* value0 = getBuffer(pinInputValues[0]);
			const float* valueN;

			for (int s = 0; s < sampleFrames; s++) {
				b = *value0 >= threshold;

				for (int i = 1; i < _autoPinCount; i++) {
					valueN = getBuffer(pinInputValues[i]);
					b = valueN[s] >= threshold || b;
				}

				*output++ = b ? valTrue : valFalse;
				++value0;
			}
		}
		else {
			std::memset(output, 0, sampleFrames * sizeof(float));
		}
	}
	//--------------------------------------------------------------
	void subProcessNOR(int sampleFrames) {
		float* __restrict output = getBuffer(pinOutputValue);
		const float threshold = 0.1f;
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		bool b;

		if (_autoPinCount > 0) {
			const float* value0 = getBuffer(pinInputValues[0]);
			const float* valueN;

			for (int s = 0; s < sampleFrames; s++) {
				b = *value0 >= threshold;

				for (int i = 1; i < _autoPinCount; i++) {
					valueN = getBuffer(pinInputValues[i]);
					b = !(valueN[s] >= threshold || b);
				}

				*output++ = b ? valTrue : valFalse;
				++value0;
			}
		}
		else {
			std::memset(output, 0, sampleFrames * sizeof(float));
		}
	}
	//--------------------------------------------------------------
	void subProcessNAND(int sampleFrames) {
		float* __restrict output = getBuffer(pinOutputValue);
		const float threshold = 0.1f;
		const float valTrue = 0.5f;
		const float valFalse = 0.0f;
		bool b;

		if (_autoPinCount > 0) {
			const float* value0 = getBuffer(pinInputValues[0]);
			const float* valueN;

			for (int s = 0; s < sampleFrames; s++) {
				b = *value0 >= threshold;

				for (int i = 1; i < _autoPinCount; i++) {
					valueN = getBuffer(pinInputValues[i]);
					b = !(valueN[s] >= threshold && b);
				}

				*output++ = b ? valTrue : valFalse;
				++value0;
			}
		}
		else {
			std::memset(output, 0, sampleFrames * sizeof(float));
		}
	}
	//==============================================================
private:
	AudioOutPin      pinOutputValue;
	IntInPin         pinLogicType;
	AudioInPin*      pinInputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 2;
};
//------------------------------------------------------------------
namespace
{
	auto r1 = Register<LogicGateVolts>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicGateDspVolts" name="Roy Logic Gate(Volts)" category="RoyTech Components/Logic/Logic Gate"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_gate.html">
  <Audio>
	<Pin name="Result Out" datatype="float" rate="audio" direction="out" />
	<Pin name="Logic Mode" datatype="enum" direction="in" default="0" metadata="AND,OR,NAND,NOR" noAutomation="true"/>
	<Pin name="Spare Input" datatype="float" rate="audio" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
class LogicGateDsp : public Processor {
public:
	//==============================================================
	LogicGateDsp(void)
		: pinInputValues(0)
		, _autoPinCount(0)
	{}
	//--------------------------------------------------------------
	~LogicGateDsp(void) {
		if (pinInputValues != 0)
			delete[] pinInputValues;
	}
	//--------------------------------------------------------------
	gmpi::ReturnCode open(api::IUnknown* phost) override {
		if (Processor::open(phost) == ReturnCode::Ok) {
			if (!host.isNull()) {
				synthedit::PinInformation pinInfo(host);

				_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

				if (_autoPinCount > 0) {
					pinInputValues = new BoolInPin[_autoPinCount];

					for (int i = 0; i < _autoPinCount; i++) {
						init(pinInputValues[i]);
					}
				}
			}

			return ReturnCode::Ok;
		}

		return ReturnCode::Fail;
	}
	//--------------------------------------------------------------
	void onSetPins(void) override {
		if (_autoPinCount > 0) {
			const int logicType = pinLogicType;
			bool b = pinInputValues[0];

			for (int i = 1; i < _autoPinCount; i++) {
				b = roy::Logic(logicType, pinInputValues[i], b);
			}

			pinResultOut = b;
		}
	}
	//==============================================================
private:
	BoolOutPin       pinResultOut;
	IntInPin         pinLogicType;
	BoolInPin*       pinInputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 2;
};
//------------------------------------------------------------------
namespace
{
	auto r2 = Register<LogicGateDsp>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicGateDsp" name="Roy Logic Gate(Dsp)" category="RoyTech Components/Logic/Logic Gate"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_gate.html">
  <Audio>
	<Pin name="Result Out" datatype="bool" direction="out" />
	<Pin name="Logic Mode" datatype="enum" direction="in" default="0" metadata="AND,OR,NAND,NOR" noAutomation="true"/>
	<Pin name="Spare Input" datatype="bool" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </Audio>
</Plugin>
)XML");
}
//==================================================================
#include "helpers/GmpiPluginEditor.h"

using namespace gmpi::editor;
//------------------------------------------------------------------
class LogicGateGui : public PluginEditorNoGui {
public:
	//==============================================================
	LogicGateGui(void)
		: pinInputValues(0)
		, _autoPinCount(0)
	{}
	//--------------------------------------------------------------
	~LogicGateGui(void) {
		if (pinInputValues != 0)
			delete[] pinInputValues;
	}
	//--------------------------------------------------------------
	ReturnCode initialize() override {
		if (!editorHost.isNull()) {
			synthedit::PinInformation pinInfo(editorHost);

			_autoPinCount = static_cast<int>(pinInfo.pins.size() - _fixedPinCount);

			if (_autoPinCount > 0) {
				pinInputValues = new Pin<bool>[_autoPinCount];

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
		if (pinIndex == 1)
			CalcGate();
		else if (_autoPinCount > 0 && pinIndex >= _fixedPinCount)
			CalcGate();

		return ReturnCode::Ok;
	}
	//==============================================================
private:
	void CalcGate(void) {
		if (_autoPinCount <= 0)
			return;

		const int logicType = pinLogicType.value;
		bool b = pinInputValues[0].value;

		for (int i = 1; i < _autoPinCount; i++) {
			b = roy::Logic(logicType, pinInputValues[i].value, b);
		}

		pinResultOut = b;
	}
	//--------------------------------------------------------------
	Pin<bool>        pinResultOut;
	Pin<int>         pinLogicType;
	Pin<bool>*       pinInputValues;

	int              _autoPinCount;
	static const int _fixedPinCount = 2;
};
//------------------------------------------------------------------
namespace
{
	auto r3 = Register<LogicGateGui>::withXml(R"XML(
<?xml version="1.0" encoding="utf-8" ?>

<Plugin id="GMPI_RoyLogicGateGui" name="Roy Logic Gate(Gui)" category="RoyTech Components/Logic/Logic Gate"
vendor="RoyTech Software" helpUrl="RoyComponentPack/roy_logic_gate.html">
  <GUI>
	<Pin name="Result Out" datatype="bool" direction="out" />
	<Pin name="Logic Mode" datatype="enum" direction="in" default="0" metadata="AND,OR,NAND,NOR" noAutomation="true"/>
	<Pin name="Spare Input" datatype="bool" direction="in" autoDuplicate = "true" autoRename = "true"/>
  </GUI>
</Plugin>
)XML");
}
//==================================================================

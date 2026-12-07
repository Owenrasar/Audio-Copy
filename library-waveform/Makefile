# Build the library here
all: libwaveform.a install

libwaveform.a: Waveform.o SineWaveform.o SquareWaveform.o SawtoothWaveform.o TriangleWaveform.o Waveforms.o WaveformFactory.o
	ar crus $@ $^

Waveform.o: Waveform.cpp Waveform.h
	g++ -I ../include -o $@ -c $<

SineWaveform.o: SineWaveform.cpp SineWaveform.h
	g++ -I ../include -o $@ -c $<

SquareWaveform.o: SquareWaveform.cpp SquareWaveform.h
	g++ -I ../include -o $@ -c $<

SawtoothWaveform.o: SawtoothWaveform.cpp SawtoothWaveform.h
	g++ -I ../include -o $@ -c $<

TriangleWaveform.o: TriangleWaveform.cpp TriangleWaveform.h
	g++ -I ../include -o $@ -c $<

Waveforms.o: Waveforms.cpp Waveforms.h
	g++ -I ../include -o $@ -c $<

WaveformFactory.o: WaveformFactory.cpp WaveformFactory.h
	g++ -I ../include -o $@ -c $<

# Install the library for other parts of the project to use
install: ../lib/libwaveform.a ../include/Waveform.h ../include/SineWaveform.h ../include/SquareWaveform.h ../include/SawtoothWaveform.h ../include/TriangleWaveform.h ../include/Waveforms.h ../include/WaveformFactory.h

../lib/libwaveform.a: libwaveform.a
	cp $< $@

../include/Waveform.h: Waveform.h
	cp $< $@

../include/SineWaveform.h: SineWaveform.h
	cp $< $@

../include/SquareWaveform.h: SquareWaveform.h
	cp $< $@

../include/SawtoothWaveform.h: SawtoothWaveform.h
	cp $< $@

../include/TriangleWaveform.h: TriangleWaveform.h
	cp $< $@

../include/Waveforms.h: Waveforms.h
	cp $< $@

../include/WaveformFactory.h: WaveformFactory.h
	cp $< $@
	
clean:
	-rm -f *.o libwaveform.a

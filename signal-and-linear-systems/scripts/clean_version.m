
Ee017 dt system tp085792 · M
%% EE017-4-2-Signals and Linear Systems
%  Open-Ended Lab: Discrete Time System using Z-Transform
%  TP085792
 
clear; clc; close all;
 
%% 1. Input signal parameters
% Three harmonic components, f1 fixed by TP number (last 3 digits)
f1 = 792;    % Hz - from TP085792
f2 = 3500;   % Hz
f3 = 12000;  % Hz
 
% Amplitude of each tone (differ so peaks are distinguishable on spectrum)
A_amp1 = 1.0;
A_amp2 = 0.7;
A_amp3 = 0.5;
 
fprintf('Harmonic components: f1 = %d Hz, f2 = %d Hz, f3 = %d Hz\n', f1, f2, f3);
 
%% 2. CT signal (high-rate approximation, for comparison only)
% Oversampled 200 kHz signal used only to plot a "smooth" reference curve
fs_ct = 200000;
t_ct  = 0:1/fs_ct:0.01;   % 10 ms window
 
x_ct = A_amp1*sin(2*pi*f1*t_ct) + A_amp2*sin(2*pi*f2*t_ct) + A_amp3*sin(2*pi*f3*t_ct);
 
%% 3. DT sampling
% Nyquist check: fs > 2*f_max -> 48000 > 24000, satisfied
fs = 48000;
Ts = 1/fs;
N  = round(0.01*fs);   % 480 samples for 10 ms
n  = 0:N-1;             % sample index
t_n = n*Ts;             % sample index converted to real time
 
% Real discrete input signal x(n) - built same as x_ct but at real fs
x = A_amp1*sin(2*pi*f1*t_n) + A_amp2*sin(2*pi*f2*t_n) + A_amp3*sin(2*pi*f3*t_n);
 
% Plot CT reference vs actual DT samples, to confirm sampling is accurate
figure('Name','CT signal vs Sampled DT signal');
plot(t_ct*1000, x_ct, 'b-', 'LineWidth', 1); hold on;
stem(t_n*1000, x, 'r', 'filled', 'MarkerSize', 3);
xlabel('Time (ms)'); ylabel('Amplitude');
title('Continuous-Time Signal (approx.) vs Sampled DT Signal x(n)');
legend('CT signal (approx.)','DT samples x(n)');
xlim([0 2]); grid on;
 
%% 4. DT system definition
% Difference equation: y(n) = A1 y(n-1) + A2 y(n-2) + x(n) + A3 x(n-1)
A1 = 0.6;
A2 = -0.3;
A3 = 0.4;
 
% Z-transform of the equation -> H(z) = (1+A3 z^-1)/(1-A1 z^-1-A2 z^-2)
% num/den store these coefficients for use with filter()
num = [1 A3];        % feedforward (x-path) coefficients
den = [1 -A1 -A2];   % feedback (y-path) coefficients
 
% Poles = roots of denominator; stability requires |pole| < 1
poles = roots(den);
fprintf('System poles: %s\n', mat2str(poles, 4));
 
if all(abs(poles) < 1)
    disp('System is STABLE (all poles inside unit circle).');
else
    disp('WARNING: System is UNSTABLE (pole(s) outside unit circle).');
end
 
%% 5a. Output response y(n)
% filter() runs the difference equation on x(n) sample-by-sample
y = filter(num, den, x);
 
figure('Name','Input x(n) and Output y(n)');
subplot(2,1,1);
stem(n, x, 'b', 'filled', 'MarkerSize', 3);
xlabel('n (samples)'); ylabel('x(n)');
title('DT Input Signal x(n)'); grid on;
 
subplot(2,1,2);
stem(n, y, 'r', 'filled', 'MarkerSize', 3);
xlabel('n (samples)'); ylabel('y(n)');
title('DT Output Response y(n)'); grid on;
 
%% 5b. Frequency spectrum of x(n) and y(n)
% FFT shows which frequencies are present in each signal, and how strong
NFFT = 4096;
X_f = fft(x, NFFT);
Y_f = fft(y, NFFT);
f_axis = (0:NFFT-1)*(fs/NFFT);   % bin index -> Hz
halfN = NFFT/2;                    % keep only 0 to Nyquist (mirror discarded)
 
figure('Name','Frequency Spectra of x(n) and y(n)');
subplot(2,1,1);
plot(f_axis(1:halfN)/1000, abs(X_f(1:halfN))/N, 'b', 'LineWidth', 1.2);
xlabel('Frequency (kHz)'); ylabel('|X(f)|');
title('Frequency Spectrum of Input x(n)'); grid on;
xlim([0 20]);
 
subplot(2,1,2);
plot(f_axis(1:halfN)/1000, abs(Y_f(1:halfN))/N, 'r', 'LineWidth', 1.2);
xlabel('Frequency (kHz)'); ylabel('|Y(f)|');
title('Frequency Spectrum of Output y(n)'); grid on;
xlim([0 20]);
 
%% 5c. Impulse response
% System's output to a single unit impulse - reveals its natural behavior
n_ir = 0:99;
impulse_in = [1 zeros(1, length(n_ir)-1)];   % one "1" then zeros
h_n = filter(num, den, impulse_in);
 
figure('Name','Impulse Response');
stem(n_ir, h_n, 'm', 'filled', 'MarkerSize', 3);
xlabel('n (samples)'); ylabel('h(n)');
title('Impulse Response of the DT System'); grid on;
 
%% 5d. Step response
% System's output when input switches on and stays on
n_sr = 0:99;
step_in = ones(1, length(n_sr));
s_n = filter(num, den, step_in);
 
figure('Name','Step Response');
stem(n_sr, s_n, 'g', 'filled', 'MarkerSize', 3);
xlabel('n (samples)'); ylabel('s(n)');
title('Step Response of the DT System'); grid on;
 
%% 5e. Frequency response (freqz unavailable - evaluated manually on unit circle)
% H(z) evaluated at z = e^(-jw) for a range of test frequencies
f_resp = linspace(0, fs/2, 2000);       % test frequencies, 0 to Nyquist
zinv   = exp(-1j*2*pi*f_resp/fs);       % z^-1 at each test frequency
H = (1 + A3*zinv) ./ (1 - A1*zinv - A2*zinv.^2);
 
figure('Name','Frequency Response of the DT System');
subplot(2,1,1);
plot(f_resp/1000, 20*log10(abs(H)), 'b', 'LineWidth', 1.2);
xlabel('Frequency (kHz)'); ylabel('Magnitude (dB)');
title('Magnitude Response |H(f)|'); grid on;
 
subplot(2,1,2);
plot(f_resp/1000, angle(H)*180/pi, 'r', 'LineWidth', 1.2);
xlabel('Frequency (kHz)'); ylabel('Phase (degrees)');
title('Phase Response \angle H(f)'); grid on;
 
% Pole-zero plot (zplane unavailable - plotted manually)
zeros_h = roots(num);
poles_h = roots(den);
 
figure('Name','Pole-Zero Plot');
theta = linspace(0, 2*pi, 200);
plot(cos(theta), sin(theta), 'w--', 'LineWidth', 1.5); hold on;   % unit circle
plot(real(zeros_h), imag(zeros_h), 'bo', 'MarkerSize', 8, 'LineWidth', 1.5);
plot(real(poles_h), imag(poles_h), 'rx', 'MarkerSize', 10, 'LineWidth', 1.5);
xlabel('Real Part'); ylabel('Imaginary Part');
title('Pole-Zero Plot of H(z)');
legend('Unit circle', 'Zeros', 'Poles');
axis equal; grid on;
 
%% 6. Summary
% Print key parameters and results together for quick reference
fprintf('\n--- SUMMARY ---\n');
fprintf('f1 = %d Hz, f2 = %d Hz, f3 = %d Hz\n', f1, f2, f3);
fprintf('Sampling frequency fs = %d Hz (Nyquist = %d Hz)\n', fs, 2*f3);
fprintf('A1 = %.2f, A2 = %.2f, A3 = %.2f\n', A1, A2, A3);
fprintf('Poles: %s\n', mat2str(poles, 4));
 

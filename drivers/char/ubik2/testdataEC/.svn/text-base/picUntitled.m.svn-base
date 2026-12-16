function ttt
clear
algo='wnlms'
version='1'
device = '-dpng'

figure(1)
test='WN'

[t,H1] = plotdata(sprintf('%s_filt1_6.0_dB_Test=%s.aud.it',algo,test))
[t,H2] = plotdata(sprintf('%s_filt1_25.0_dB_Test=%s.aud.it',algo,test))
[t,H3] = plotdata(sprintf('%s_filt1_40.0_dB_Test=%s.aud.it',algo,test))

plot(t,H1,t,H2,t,H3), grid
legend('ERL= 6 dB','ERL=25 dB','ERL=40 dB')
ylabel('dBm0')
xlabel('t')
axis([t(1) t(end) -80 -10])
title(sprintf('%s SVN:%s, Test = %s, G.168 Echofilter 1',algo,version,test) ,'interpreter','none')

 fn = sprintf('t1_%s_%s_%s',algo,version,test);  print( gcf, device, fn )
 
figure(2)
test='G168_CSS_Singletalk'

[t,H1] = plotdata(sprintf('%s_filt1_6.0_dB_Test=%s.aud.it',algo,test))
[t,H2] = plotdata(sprintf('%s_filt1_25.0_dB_Test=%s.aud.it',algo,test))
[t,H3] = plotdata(sprintf('%s_filt1_40.0_dB_Test=%s.aud.it',algo,test))

plot(t,H1,t,H2,t,H3), grid
legend('ERL= 6 dB','ERL=25 dB','ERL=40 dB')
ylabel('dBm0')
xlabel('t')
axis([t(1) t(end) -80 -10])
title(sprintf('%s SVN:%s, Test = %s, G.168 Echofilter 1',algo,version,test),'interpreter','none')

 fn = sprintf('t2_%s_%s_%s',algo,version,test);  print( gcf, device, fn )

figure(3)
test='emil2_mitpause'

[t,H1] = plotdata(sprintf('%s_filt1_6.0_dB_Test=%s.aud.it',algo,test))
[t,H2] = plotdata(sprintf('%s_filt1_12.0_dB_Test=%s.aud.it',algo,test))
[t,H3] = plotdata(sprintf('%s_filt1_25.0_dB_Test=%s.aud.it',algo,test))

subplot 311, plot(t,H1), grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 6dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
grid minor
subplot 312, plot(t,H2), grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 12dB',algo,version,test),'Interpreter','none')
grid minor
axis([t(1) t(end) -80 -10])
subplot 313, plot(t,H3), grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 25dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
grid minor 
fn = sprintf('t3_%s_%s_%s',algo,version,test);  print( gcf, device, fn )

figure(4)
test='emil2_mitpause'

[t,H1] = plotdata(sprintf('%s_filt1_35.0_dB_Test=%s.aud.it',algo,test))
[t,H2] = plotdata(sprintf('%s_filt1_40.0_dB_Test=%s.aud.it',algo,test))
[t,H3] = plotdata(sprintf('%s_filt1_60.0_dB_Test=%s.aud.it',algo,test))

subplot 311, plot(t,H1), grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 35dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
grid minor
subplot 312, plot(t,H2), grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 40dB',algo,version,test),'Interpreter','none')
grid minor
axis([t(1) t(end) -80 -10])
subplot 313, plot(t,H3), grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 60dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
grid minor 
fn = sprintf('t4_%s_%s_%s',algo,version,test);  print( gcf, device, fn )

figure(5)
test='emil2_orig'

[t,H1,H01] = plotdata(sprintf('%s_filt1_6.0_dB_Test=%s.aud.it',algo,test))
[t,H2,H02] = plotdata(sprintf('%s_filt1_12.0_dB_Test=%s.aud.it',algo,test))
[t,H3,H03] = plotdata(sprintf('%s_filt1_25.0_dB_Test=%s.aud.it',algo,test))


subplot 321, plot(t,H01,t,H1,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 6dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
legend('echo','cancelled echo')
grid minor
subplot 323, plot(t,H02,t,H2,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 12dB',algo,version,test),'Interpreter','none')
legend('echo','cancelled echo')
grid minor
axis([t(1) t(end) -80 -10])
subplot 325, plot(t,H03,t,H3,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 25dB',algo,version,test),'Interpreter','none')
legend('echo','cancelled echo')
axis([t(1) t(end) -80 -10])
grid minor 


[t,H1] = plotdata(sprintf('%s_filt1_35.0_dB_Test=%s.aud.it',algo,test))
[t,H2] = plotdata(sprintf('%s_filt1_40.0_dB_Test=%s.aud.it',algo,test))
[t,H3] = plotdata(sprintf('%s_filt1_60.0_dB_Test=%s.aud.it',algo,test))

[t,H1,H01] = plotdata(sprintf('%s_filt1_35.0_dB_Test=%s.aud.it',algo,test))
[t,H2,H02] = plotdata(sprintf('%s_filt1_40.0_dB_Test=%s.aud.it',algo,test))
[t,H3,H03] = plotdata(sprintf('%s_filt1_60.0_dB_Test=%s.aud.it',algo,test))

subplot 322, plot(t,H01,t,H1,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 35dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
legend('echo','cancelled echo')
grid minor
subplot 324, plot(t,H02,t,H2,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 40dB',algo,version,test),'Interpreter','none')
grid minor
legend('echo','cancelled echo')
axis([t(1) t(end) -80 -10])
subplot 326, plot(t,H03,t,H3,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 60dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
legend('echo','cancelled echo')
grid minor 
fn = sprintf('t5_%s_%s_%s',algo,version,test);  print( gcf, device, fn )

figure(6)
test = 'dtag_voices'
[t,H1,H01] = plotdata(sprintf('%s_filt1_12.0_dB_Test=%s.au.it',algo,test))
plot(t,H01,t,H1);
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 12 dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
legend('echo','cancelled echo')
grid minor 
fn = sprintf('t6_%s_%s_%s',algo,version,test);  print( gcf,device, fn )



figure(7)
test='emil2_vertauscht'

[t,H1,H01] = plotdata(sprintf('%s_filt1_6.0_dB_Test=%s.aud.it',algo,test))
[t,H2,H02] = plotdata(sprintf('%s_filt1_12.0_dB_Test=%s.aud.it',algo,test))
[t,H3,H03] = plotdata(sprintf('%s_filt1_25.0_dB_Test=%s.aud.it',algo,test))


subplot 321, plot(t,H01,t,H1,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 6dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
legend('echo','cancelled echo')
grid minor
subplot 323, plot(t,H02,t,H2,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 12dB',algo,version,test),'Interpreter','none')
legend('echo','cancelled echo')
grid minor
axis([t(1) t(end) -80 -10])
subplot 325, plot(t,H03,t,H3,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 25dB',algo,version,test),'Interpreter','none')
legend('echo','cancelled echo')
axis([t(1) t(end) -80 -10])
grid minor 


test='emil2_vertauscht'

[t,H1] = plotdata(sprintf('%s_filt1_35.0_dB_Test=%s.aud.it',algo,test))
[t,H2] = plotdata(sprintf('%s_filt1_40.0_dB_Test=%s.aud.it',algo,test))
[t,H3] = plotdata(sprintf('%s_filt1_60.0_dB_Test=%s.aud.it',algo,test))

[t,H1,H01] = plotdata(sprintf('%s_filt1_35.0_dB_Test=%s.aud.it',algo,test))
[t,H2,H02] = plotdata(sprintf('%s_filt1_40.0_dB_Test=%s.aud.it',algo,test))
[t,H3,H03] = plotdata(sprintf('%s_filt1_60.0_dB_Test=%s.aud.it',algo,test))

subplot 322, plot(t,H01,t,H1,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 35dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
legend('echo','cancelled echo')
grid minor
subplot 324, plot(t,H02,t,H2,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 40dB',algo,version,test),'Interpreter','none')
grid minor
legend('echo','cancelled echo')
axis([t(1) t(end) -80 -10])
subplot 326, plot(t,H03,t,H3,'r')
grid, ylabel('dBm0'), xlabel('t'), title(sprintf('%s %s, %s, ERL = 60dB',algo,version,test),'Interpreter','none')
axis([t(1) t(end) -80 -10])
legend('echo','cancelled echo')
grid minor 
fn = sprintf('t7_%s_%s_%s',algo,version,test);  print( gcf, device, fn )



function [t,H,H2] = plotdata(filna)
itload(filna);

t=128/8000*(1:length(cancelledecholevel2))
H = cancelledecholevel2;

H2 = echolevel;

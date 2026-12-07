% FLOW FIELD WITH RECTANGULAR OBSTACLE – FIXED
% Fixes applied:
%   1. alpha changed from 0.85 to 0.75 (assignment requires 0 < alpha < 0.8)
%   2. Time window corrected to 0 < t < 3s (assignment spec)
%   3. Snapshots now at t = 0.75, 1.5, 2.25, 3.0s (evenly spaced within window)
%   4. Streakline injection times capped at 2.0s (within window)
% ---------------------------------------------------------------
clear; clc; close all

%% -----------------------------
% PARAMETERS
% -----------------------------
a     = 0.9;      % strain rate (1/s)
b     = 1.6;      % rotational strength (1/s)
omega = pi/2;     % unsteady frequency (rad/s)

%% -----------------------------
% DOMAIN
% -----------------------------
[x,y] = meshgrid(linspace(-2,2,45), linspace(-2,2,45));

%% -----------------------------
% STAGNATION POINT
% -----------------------------
xs = -0.8;
ys =  0.9;

%% -----------------------------
% RECTANGULAR OBSTACLE
% -----------------------------
L    = 0.15;    % half-width  (total width  = 0.3)
H    = 0.15;    % half-height (total height = 0.3)
xc   = 0.7;     % obstacle centre x
yc   = -0.1;    % obstacle centre y
Rinf = 0.75;    % influence radius (5x half-size, smooth far-field decay)

% Obstacle influence function (computed once — it is time-independent)
dx_grid = x - xc;
dy_grid = y - yc;
r_grid  = sqrt(dx_grid.^2 + dy_grid.^2);
atten   = exp(-(r_grid/Rinf).^2);

%% -----------------------------
% OBSTACLE PARAMETERS (FIXED)
%   alpha = 0.75  (was 0.85 — violated 0 < alpha < 0.8)
%   beta  = 0.6   (unchanged — satisfies 0 < beta < 0.8)
% -----------------------------
alpha = 0.75;
beta  = 0.6;

%% -----------------------------
% TIME SNAPSHOTS (within 0 < t < 3s)
% -----------------------------
t_snapshots = [0.75, 1.5, 2.25, 3.0];

%% -----------------------------
% FIGURE 1: VELOCITY FIELD EVOLUTION (2x2 GRID)
% -----------------------------
figure('Name','Velocity Field Evolution (With Obstacle)', ...
       'Color','w','Position',[100 100 1000 800])

for i = 1:4
    subplot(2,2,i)
    hold on

    current_t = t_snapshots(i);
    u_free = a*(x - xs) - b*(y - ys)*sin(omega*current_t);
    v_free = b*(x - xs)*sin(omega*current_t) - a*(y - ys);

    % Apply obstacle modification
    u = u_free .* (1 - alpha*atten) - beta*atten .* sign(dx_grid).*abs(v_free);
    v = v_free .* (1 - alpha*atten) + beta*atten .* sign(dx_grid).*abs(u_free);
    Vmag = sqrt(u.^2 + v.^2);

    contourf(x,y,Vmag,20,'LineStyle','none');
    quiver(x,y,u,v,0.6,'k')
    drawRectangle(xc,yc,L,H)
    colorbar; axis equal; axis([-2 2 -2 2]);
    xlabel('x'); ylabel('y');
    title(['Velocity Field at t = ' num2str(current_t) 's']);
    grid on
end
sgtitle('Velocity Field Evolution (With Obstacle)','FontWeight','bold')

%% -----------------------------
% FIGURE 2: STREAMLINES EVOLUTION (2x2 GRID)
% -----------------------------
figure('Name','Streamlines Evolution (With Obstacle)', ...
       'Color','w','Position',[150 150 1000 800])

for i = 1:4
    subplot(2,2,i)
    hold on

    current_t = t_snapshots(i);
    u_free = a*(x - xs) - b*(y - ys)*sin(omega*current_t);
    v_free = b*(x - xs)*sin(omega*current_t) - a*(y - ys);

    u = u_free .* (1 - alpha*atten) - beta*atten .* sign(dx_grid).*abs(v_free);
    v = v_free .* (1 - alpha*atten) + beta*atten .* sign(dx_grid).*abs(u_free);
    Vmag = sqrt(u.^2 + v.^2);

    contourf(x,y,Vmag,25,'LineStyle','none');
    h = streamslice(x,y,u,v,1.6);
    set(h,'Color','k','LineWidth',1.2)
    drawRectangle(xc,yc,L,H)
    colorbar; axis equal; axis([-2 2 -2 2]);
    xlabel('x'); ylabel('y');
    title(['Streamlines at t = ' num2str(current_t) 's']);
    grid on
end
sgtitle('Streamlines Evolution (With Obstacle)','FontWeight','bold')

%% -----------------------------
% FIGURE 3: PATHLINE EVOLUTION (2x2 GRID)
% -----------------------------
Xinit = [-0.5; -0.1];

figure('Name','Pathline Evolution (With Obstacle)', ...
       'Color','w','Position',[200 100 1000 800]);

for i = 1:4
    subplot(2,2,i)
    hold on

    current_t = t_snapshots(i);
    u_free = a*(x - xs) - b*(y - ys)*sin(omega*current_t);
    v_free = b*(x - xs)*sin(omega*current_t) - a*(y - ys);

    u_bg   = u_free .* (1 - alpha*atten) - beta*atten .* sign(dx_grid).*abs(v_free);
    v_bg   = v_free .* (1 - alpha*atten) + beta*atten .* sign(dx_grid).*abs(u_free);
    Vmag_bg = sqrt(u_bg.^2 + v_bg.^2);

    contourf(x,y,Vmag_bg,25,'LineStyle','none');

    % Integrate particle from t=0 to current snapshot
    [~, X_sol] = ode45(@(t,X) particleODE_obstacle(t,X,a,b,omega,xs,ys,xc,yc,Rinf,alpha,beta), ...
                       [0 current_t], Xinit);

    plot(X_sol(:,1), X_sol(:,2), 'r','LineWidth',2.5)
    plot(Xinit(1), Xinit(2), 'ro','MarkerFaceColor','r','MarkerSize',6)
    plot(X_sol(end,1), X_sol(end,2), 'ko','MarkerFaceColor','k','MarkerSize',6)

    drawRectangle(xc,yc,L,H)
    axis equal; axis([-2 2 -2 2]); xlabel('x'); ylabel('y');
    title(['Pathline at t = 0 to ' num2str(current_t) 's']); grid on
end
sgtitle('Pathline Evolution (With Obstacle)','FontWeight','bold')

%% -----------------------------
% FIGURE 4: STREAKLINE EVOLUTION (2x2 GRID)
% -----------------------------
t_obs_list = [0.5, 1.0, 1.5, 2.0];   % all within 0 < t < 3s
x_inj     = -0.5;
y_inj     = -0.1;
t_inj_all = linspace(0, 2.0, 25);    % release times capped at last obs time

figure('Name','Streakline Evolution (With Obstacle)', ...
       'Color','w','Position',[250 100 1000 800]);

for i = 1:4
    subplot(2,2,i)
    hold on

    current_t_obs = t_obs_list(i);
    u_free = a*(x - xs) - b*(y - ys)*sin(omega*current_t_obs);
    v_free = b*(x - xs)*sin(omega*current_t_obs) - a*(y - ys);

    u_bg   = u_free .* (1 - alpha*atten) - beta*atten .* sign(dx_grid).*abs(v_free);
    v_bg   = v_free .* (1 - alpha*atten) + beta*atten .* sign(dx_grid).*abs(u_free);
    Vmag_bg = sqrt(u_bg.^2 + v_bg.^2);

    contourf(x,y,Vmag_bg,25,'LineStyle','none');

    for k = 1:length(t_inj_all)
        t_release = t_inj_all(k);
        if t_release < current_t_obs   % strict < avoids tspan = [T, T] error
            [~, X_sol] = ode45(@(t,X) particleODE_obstacle(t,X,a,b,omega,xs,ys,xc,yc,Rinf,alpha,beta), ...
                               [t_release current_t_obs], [x_inj; y_inj]);
            plot(X_sol(end,1), X_sol(end,2), 'r.','MarkerSize',18)
        end
    end

    plot(x_inj, y_inj, 'ko','MarkerFaceColor','y','MarkerSize',8)
    drawRectangle(xc,yc,L,H)
    axis equal; axis([-2 2 -2 2]); xlabel('x'); ylabel('y');
    title(['Streakline at t_{obs} = ' num2str(current_t_obs) 's']); grid on
end
sgtitle('Streakline Evolution (With Obstacle)','FontWeight','bold')

%% -----------------------------
% HELPER FUNCTIONS
% -----------------------------

function dXdt = particleODE_obstacle(t,X,a,b,omega,xs,ys,xc,yc,Rinf,alpha,beta)
    x = X(1); y = X(2);

    % Base flow
    u = a*(x - xs) - b*(y - ys)*sin(omega*t);
    v = b*(x - xs)*sin(omega*t) - a*(y - ys);

    % Obstacle influence
    dx   = x - xc;
    r    = sqrt(dx^2 + (y - yc)^2);
    att  = exp(-(r/Rinf)^2);

    % Modified velocities
    u_mod = u*(1 - alpha*att) - beta*att*sign(dx)*abs(v);
    v_mod = v*(1 - alpha*att) + beta*att*sign(dx)*abs(u);

    dXdt = [u_mod; v_mod];
end

function drawRectangle(xc,yc,L,H)
    rectangle('Position',[xc-L, yc-H, 2*L, 2*H], ...
              'FaceColor',[0.8 0.8 0.8],'EdgeColor','k','LineWidth',1.6)
end
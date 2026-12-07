% FLOW FIELD WITHOUT OBSTACLE – FIXED
% Fixes applied:
%   1. Time window corrected to 0 < t < 3s (assignment spec)
%   2. Snapshots now at t = 0.75, 1.5, 2.25, 3.0s (evenly spaced within window)
% ---------------------------------------------------------------
clear; clc; close all

%% -----------------------------
% PARAMETERS
% -----------------------------
a     = 0.9;      % strain rate (1/s)
b     = 1.6;      % rotational strength (1/s)
omega = pi/2;     % unsteady frequency (rad/s) — full cycle every 4s, window = 3s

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
% TIME SNAPSHOTS (within 0 < t < 3s)
% -----------------------------
t_snapshots = [0.75, 1.5, 2.25, 3.0];

%% -----------------------------
% FIGURE 1: VELOCITY FIELD EVOLUTION (2x2 GRID)
% -----------------------------
figure('Name','Velocity Field Evolution (No Obstacle)', ...
       'Color','w','Position',[100 100 1000 800])

for i = 1:4
    subplot(2,2,i)
    hold on

    current_t = t_snapshots(i);
    u = a*(x - xs) - b*(y - ys)*sin(omega*current_t);
    v = b*(x - xs)*sin(omega*current_t) - a*(y - ys);
    Vmag = sqrt(u.^2 + v.^2);

    contourf(x,y,Vmag,20,'LineStyle','none');
    quiver(x,y,u,v,0.6,'k')
    colorbar; axis equal; axis([-2 2 -2 2]);
    xlabel('x'); ylabel('y');
    title(['Velocity Field at t = ' num2str(current_t) 's']);
    grid on
end
sgtitle('Velocity Field Evolution (No Obstacle)','FontWeight','bold')

%% -----------------------------
% FIGURE 2: STREAMLINES EVOLUTION (2x2 GRID)
% -----------------------------
figure('Name','Streamlines Evolution (No Obstacle)', ...
       'Color','w','Position',[150 150 1000 800])

for i = 1:4
    subplot(2,2,i)
    hold on

    current_t = t_snapshots(i);
    u = a*(x - xs) - b*(y - ys)*sin(omega*current_t);
    v = b*(x - xs)*sin(omega*current_t) - a*(y - ys);
    Vmag = sqrt(u.^2 + v.^2);

    contourf(x,y,Vmag,25,'LineStyle','none');
    h = streamslice(x,y,u,v,1.6);
    set(h,'Color','k','LineWidth',1.2)
    colorbar; axis equal; axis([-2 2 -2 2]);
    xlabel('x'); ylabel('y');
    title(['Streamlines at t = ' num2str(current_t) 's']);
    grid on
end
sgtitle('Streamlines Evolution (No Obstacle)','FontWeight','bold')

%% -----------------------------
% FIGURE 3: PATHLINE EVOLUTION (2x2 GRID)
% -----------------------------
Xinit = [-0.5; -0.1];

figure('Name','Pathline Evolution (No Obstacle)', ...
       'Color','w','Position',[200 100 1000 800]);

for i = 1:4
    subplot(2,2,i)
    hold on

    current_t = t_snapshots(i);
    u_bg = a*(x - xs) - b*(y - ys)*sin(omega*current_t);
    v_bg = b*(x - xs)*sin(omega*current_t) - a*(y - ys);
    Vmag_bg = sqrt(u_bg.^2 + v_bg.^2);

    contourf(x,y,Vmag_bg,25,'LineStyle','none');

    % Integrate particle from t=0 to current snapshot time
    [~, X_sol] = ode45(@(t,X) particleODE_simple(t,X,a,b,omega,xs,ys), ...
                       [0 current_t], Xinit);

    plot(X_sol(:,1), X_sol(:,2),'r','LineWidth',2.5)
    plot(Xinit(1), Xinit(2), 'ro','MarkerFaceColor','r','MarkerSize',6)
    plot(X_sol(end,1), X_sol(end,2), 'ko','MarkerFaceColor','k','MarkerSize',6)

    axis equal; axis([-2 2 -2 2]); xlabel('x'); ylabel('y');
    title(['Pathline at t = 0 to ' num2str(current_t) 's']); grid on
end
sgtitle('Pathline Evolution (No Obstacle)','FontWeight','bold')

%% -----------------------------
% FIGURE 4: STREAKLINE EVOLUTION (2x2 GRID)
% Observation times within 0 < t < 3s
% -----------------------------
t_obs_list = [0.5, 1.0, 1.5, 2.0];   % all < 3s, fine
x_inj      = -0.5;
y_inj      = -0.1;
t_inj_all  = linspace(0, 2.0, 25);   % release times up to last obs time

figure('Name','Streakline Evolution (No Obstacle)', ...
       'Color','w','Position',[250 100 1000 800]);

for i = 1:4
    subplot(2,2,i)
    hold on

    current_t_obs = t_obs_list(i);
    u_bg = a*(x - xs) - b*(y - ys)*sin(omega*current_t_obs);
    v_bg = b*(x - xs)*sin(omega*current_t_obs) - a*(y - ys);
    Vmag_bg = sqrt(u_bg.^2 + v_bg.^2);

    contourf(x,y,Vmag_bg,25,'LineStyle','none');

    for k = 1:length(t_inj_all)
        t_release = t_inj_all(k);
        if t_release < current_t_obs   % strict < avoids tspan = [T, T] error
            [~, X_sol] = ode45(@(t,X) particleODE_simple(t,X,a,b,omega,xs,ys), ...
                               [t_release current_t_obs], [x_inj; y_inj]);
            plot(X_sol(end,1), X_sol(end,2), 'r.','MarkerSize',18)
        end
    end

    plot(x_inj, y_inj, 'ko','MarkerFaceColor','y','MarkerSize',8)

    axis equal; axis([-2 2 -2 2]); xlabel('x'); ylabel('y');
    title(['Streakline at t_{obs} = ' num2str(current_t_obs) 's']); grid on
end
sgtitle('Streakline Evolution (No Obstacle)','FontWeight','bold')


%% -----------------------------
% HELPER FUNCTION
% -----------------------------
function dXdt = particleODE_simple(t,X,a,b,omega,xs,ys)
    x = X(1); y = X(2);
    u = a*(x - xs) - b*(y - ys)*sin(omega*t);
    v = b*(x - xs)*sin(omega*t) - a*(y - ys);
    dXdt = [u; v];
end
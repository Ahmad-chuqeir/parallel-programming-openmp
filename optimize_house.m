% Coursework example: minimize heating and wall material costs.
clear; clc; close all;
c0 = 20000; c1 = 300; c2 = 400;
x0 = [5; 5];
% Log variables enforce positive physical wall thicknesses.
objective = @(z) house_cost(exp(z), c0, c1, c2);
options = optimoptions('fminunc', 'Algorithm', 'quasi-newton', ...
    'Display', 'iter', 'OptimalityTolerance', 1e-8);
[zstar, fstar, exitflag] = fminunc(objective, log(x0), options);
xstar = exp(zstar);
xexact = sqrt(c0 ./ [c1; c2]);
fexact = house_cost(xexact, c0, c1, c2);
fprintf('d1 = %.6f cm\nd2 = %.6f cm\nCost = %.2f EUR\n', xstar(1), xstar(2), fstar);
fprintf('Exit flag = %d\nError versus analytic solution = %.3e cm\n', exitflag, norm(xstar-xexact));
assert(exitflag > 0 && norm(xstar-xexact) < 1e-3 && abs(fstar-fexact) < 1e-3, 'Check convergence.');
plot_cost(xstar, c0, c1, c2);

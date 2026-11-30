function K = house_cost(d, c0, c1, c2)
% Cost in EUR for two positive wall thicknesses (cm).
K = c0 * sum(1 ./ d) + c1 * d(1) + c2 * d(2);
end

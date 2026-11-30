# Numerical Optimization with MATLAB

A small educational project based on the house-building cost example from the Linear and Nonlinear Optimization coursework at HTW Dresden (WS 2025/26 course notes, Chapter 1, Section 2). The mathematical model is from the course; this repository contains a reconstructed implementation and additional visualizations, not the original lecture files.

## Problem

Find positive wall thicknesses `d1` and `d2` (cm) that minimize the combined heating and material costs (EUR).

$$K(d_1,d_2)=20000(1/d_1+1/d_2)+300d_1+400d_2$$

## Method

- MATLAB `fminunc`, quasi-Newton algorithm, starting at (5, 5) cm.
- Unlike the direct formulation in the course example, this implementation uses `d = exp(z)` to guarantee positive thicknesses.
- Analytical verification: setting the first derivatives to zero gives `d1 = sqrt(20000/300)` and `d2 = sqrt(20000/400)`.
- The Hessian of the original objective is diagonal with entries `40000/d1^3` and `40000/d2^3`, both positive for positive thicknesses. The objective is strictly convex, and the stationary point is the unique global minimum on the positive domain.

## Expected results

| Quantity | Analytical value |
|---|---:|
| Material 1 thickness | 8.164966 cm |
| Material 2 thickness | 7.071068 cm |
| Total cost | EUR 10,555.83 |
| Initial cost at (5, 5) | EUR 11,500.00 |

## Visualizations

The included images were generated independently with Python from the analytical model; they are not screenshots of a MATLAB run. The MATLAB plotting function recreates both visualizations.

![Cost contour](cost_contour.png)

![Cost surface](cost_surface.png)

## Run in MATLAB

Requires MATLAB and Optimization Toolbox. Open this folder in MATLAB and run:

```matlab
optimize_house
```

The script prints the numerical solution and checks it against the analytical solution. It also regenerates the PNG images.

## Files

- `optimize_house.m`: solver and analytical verification
- `house_cost.m`: objective function
- `plot_cost.m`: contour and surface plots
- `cost_contour.png`, `cost_surface.png`: illustrative plots

## Status and attribution

Coursework-inspired reconstruction with AI assistance. The analytical solution and plots were checked independently in Python. MATLAB was not available in the preparation environment, so run the script locally to verify numerical convergence before presenting it. No original lecture PDF or confidential data is included. Check the course's publication rules before sharing coursework publicly.

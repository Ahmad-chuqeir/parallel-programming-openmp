function plot_cost(dstar, c0, c1, c2)
[D1,D2] = meshgrid(linspace(2,18,180));
K = c0 .* (1./D1 + 1./D2) + c1.*D1 + c2.*D2;
Kstar = house_cost(dstar,c0,c1,c2);
figure;
contourf(D1,D2,K,25); colorbar; hold on;
plot(dstar(1),dstar(2),'rp','MarkerSize',13,'MarkerFaceColor','r');
xlabel('Wall thickness d1 (cm)'); ylabel('Wall thickness d2 (cm)');
title('Cost contour (EUR)');
saveas(gcf,'cost_contour.png');
figure;
surf(D1,D2,K,'EdgeColor','none'); hold on;
plot3(dstar(1),dstar(2),Kstar,'rp','MarkerSize',13,'MarkerFaceColor','r');
xlabel('Wall thickness d1 (cm)'); ylabel('Wall thickness d2 (cm)');
zlabel('Total cost (EUR)'); title('Cost surface'); colorbar; view(45,30);
saveas(gcf,'cost_surface.png');
end

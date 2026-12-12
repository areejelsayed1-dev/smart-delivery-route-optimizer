# Smart Delivery Route Optimizer

> Shortest route, lowest fuel cost.

A simple C++ tool for an Intro to C++ course project. Orders usually leave in the order they arrive, so the driver zigzags across town. This program tries different stop orders and keeps the shortest trip, saving kilometers and fuel.

**Live demo:** https://areejelsayed1-dev.github.io/smart-delivery-route-optimizer/

## How it works

1. **Arrival order:** stops start in the order the orders came in, and the trip length is measured.
2. **Swap stops:** every swap between stops is tried (recursively), then swapped back.
3. **Keep the shortest:** whenever a trip is shorter than the best so far, it is saved.

Main functions:

- `routeLength()` adds up the km from the shop, through every stop, and back.
- `findBest(pos)` tries every swap and keeps the shortest trip in `bestRoute`.
- `main()` shows a menu to load the sample data or enter new data.

## Run it

```bash
g++ delivery_route_menu.cpp -o delivery
./delivery
```

Choose `1` for the sample data (8 places, 8 orders) or `2` to enter your own places, distances and orders.

## Sample result

| | Arrival order | Best route |
|---|---|---|
| Distance | 41 km | 29 km |
| Fuel cost | 65.6 EGP | 46.4 EGP |

That is **29% less distance**. Fuel is calculated at 0.08 L/km and 20 EGP per liter.

## Files

| File | What it is |
|---|---|
| `delivery_route_menu.cpp` | The C++ program |
| `index.html` | Interactive web demo of the same algorithm |
| `Smart_Delivery_Route_Optimizer.pptx` | Project presentation (editable) |
| `Smart_Delivery_Route_Optimizer(pdf).pdf` | Project presentation (PDF) |

## Future roadmap

- Real map distances between places
- Delivery time windows
- Splitting orders between several couriers

## Author

Areej El-Sayed Saber, Communications and Computer Department
Supervised by Dr. Mai Ezz El-Din

import pygame as pg  
from collections import deque  
import random as rd  

class Cell:  
    def __init__(self, x, y):  
        self.x = x  
        self.y = y  
        self.pheromone = {2: 0, 3: 0}  # Pheromones for each ant  
        self.color = 0  # 0 for white, 1 for black  

    def set_pheromones(self, ant_id, value):  
        self.pheromone[ant_id] = value  
    
    def decay_pheromone_strength(self, ant_id, decay_rate):  
        if ant_id in self.pheromone:  
            self.pheromone[ant_id] = max(0, self.pheromone[ant_id] - decay_rate)  
    
    def get_pheromone_strength(self, ant_id):  
        return self.pheromone.get(ant_id, 0)  

class Ant:  
    def __init__(self, display, ant_id, x, y, color):  
        self.display = display  
        self.x = x  
        self.y = y  
        self.id = ant_id  
        self.dirs = deque([0, 1, 2, 3])  # Directions: 0=up, 1=right, 2=down, 3=left  
        # Movement increments for each direction  
        self.increments = deque([(0, -1), (1, 0), (0, 1), (-1, 0)])  
        self.color = color  

    def draw(self, screen, cell_size):  
        pg.draw.rect(screen, self.color, (self.x * cell_size, self.y * cell_size, cell_size, cell_size))  

    def run(self):  
        cell = self.display.grid[self.y][self.x]  # Retrieve the current cell of the grid  
        pheromone_strength_self = cell.get_pheromone_strength(self.id)  
        pheromone_strength_other = cell.get_pheromone_strength(3 if self.id == 2 else 2)  

        # Determine movement based on the cell color  
        if cell.color == 0:  # White square  
            if pheromone_strength_self > 0:  
                # 80% chance to move straight, 20% chance to turn  
                if rd.random() < 0.8:  
                    self.move_straight()  
                else:  
                    self.turn_clockwise()  
            else:  
                self.turn_clockwise()  
        else:  # Black square  
            if pheromone_strength_other > 0:  
                # 80% chance to turn, 20% chance to move straight  
                if rd.random() < 0.2:  
                    self.move_straight()  
                else:  
                    self.turn_counter_clockwise()  
            else:  
                self.turn_counter_clockwise()  

        # Flip the color of the square and release pheromone  
        cell.color = 1 - cell.color  # Flip color: 0 <-> 1  
        cell.set_pheromones(self.id, 1)  # Release pheromone (set to 1 for simplicity)  

        # Decay pheromones in the cell  
        decay_rate = cell.pheromone[self.id]/5  # Adjust decay rate as needed  
        cell.decay_pheromone_strength(self.id, decay_rate)  

    def turn_clockwise(self):  
        self.dirs.rotate(-1)  # Turn right (clockwise)  
        self.move_straight()  

    def turn_counter_clockwise(self):  
        self.dirs.rotate(1)  # Turn left (counter-clockwise)  
        self.move_straight()  

    def move_straight(self):  
        dx, dy = self.increments[self.dirs[0]]  # Get the current direction  
        self.x = (self.x + dx) % self.display.COLS  
        self.y = (self.y + dy) % self.display.ROWS  

class Display:  
    def __init__(self, ht=900, wt=1000, cell_size=10):  
        pg.init()  # Initialize all pygame modules  
        self.screen = pg.display.set_mode([wt, ht])  # Create a window  
        self.clock = pg.time.Clock()  # Create a clock  

        self.cell_size = cell_size  
        self.ROWS, self.COLS = ht // cell_size, wt // cell_size  
        self.grid = [[Cell(col, row) for col in range(self.COLS)] for row in range(self.ROWS)]  # Create a 2-D matrix  

    def draw_grid(self):  
        for row in range(self.ROWS):  
            for col in range(self.COLS):  
                color = (255, 255, 255) if self.grid[row][col].color == 0 else (0, 0, 0)  
                pg.draw.rect(self.screen, color, (col * self.cell_size, row * self.cell_size, self.cell_size, self.cell_size))  

    def run(self):  
        # Define the center starting range for ants   
        ant1 = Ant(self, ant_id=2,   
               x=rd.randint(0, self.COLS - 1),  # Allow positions anywhere in the grid  
               y=rd.randint(0, self.ROWS - 1),  # Allow positions anywhere in the grid  
               color=(255, 0, 0))  
        ant2 = Ant(self, ant_id=3,   
               x=rd.randint(0, self.COLS - 1),  # Allow positions anywhere in the grid  
               y=rd.randint(0, self.ROWS - 1),  # Allow positions anywhere in the grid  
               color=(0, 0, 255))  

        while True:  
            for event in pg.event.get():  
                if event.type == pg.QUIT:  
                    pg.quit()  
                    exit()  

            self.screen.fill((255, 255, 255))  # Clear the screen  
            self.draw_grid()  # Draw the grid  
            ant1.run()  # Update ant1's movement  
            ant2.run()  # Update ant2's movement  
            ant1.draw(self.screen, self.cell_size)  # Draw ant1  
            ant2.draw(self.screen, self.cell_size)  # Draw ant2  

            pg.display.flip()  # Update the display  
            self.clock.tick(60)  # Maintain 60 FPS  

# Start the display  
display = Display()  
display.run()

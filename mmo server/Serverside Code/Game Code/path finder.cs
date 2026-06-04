using System;
using System.Collections.Generic;
using System.Linq;

public class Pahtfinder {
    List<VECTOR> get_list_of_ubication_of_a_string(string str) {
        List<VECTOR> r = new List<VECTOR>();
        foreach(char c in str) {
            int x = 0;
            int y = 0;
            switch(c) {
                case '0': x++; break;
                case '1': x++; y++; break;
                case '2': y++; break;
                case '3': x--; y++; break;
                case '4': x--; break;
                case '5': x--; y--; break;
                case '6': y--; break;
                case '7': x++; y--; break;
            }
            r.Add(new VECTOR(x, y));
        }



        return r;
    }


    public List<VECTOR> Find(int xStart, int yStart, int xFinish, int yFinish, Func<int, int, bool> collision) {
        // number of possible directions to go at any position
        int dir = 8;

        int[] dx = { 1, 1, 0, -1, -1, -1, 0, 1 };
        int[] dy = { 0, 1, 1, 1, 0, -1, -1, -1 };
        priority_queue[] pq = new priority_queue[2]; // pqueue of open (not-yet-tried) nodes
        pq[0] = new priority_queue();
        pq[1] = new priority_queue();

        int pqi = 0; // pq index
        node n0 = new node(xStart, yStart, 0, 0); // mapp
        node m0;
        int i = 0, j = 0, x = 0, y = 0, xdx = 0, ydy = 0;
        int c;

        Dictionary<int, Dictionary<int, int>> closed_nodes_map = new Dictionary<int, Dictionary<int, int>>(); // map of closed (tried-out) nodes
        Dictionary<int, Dictionary<int, int>> open_nodes_map = new Dictionary<int, Dictionary<int, int>>(); // map of open (not-yet-tried) nodes
        Dictionary<int, Dictionary<int, int>> dir_map = new Dictionary<int, Dictionary<int, int>>(); // map of directions

        // create the start node and push into list of open nodes
        n0.updatePriority(xFinish, yFinish);
        pq[pqi].push(n0);

        if(!open_nodes_map.ContainsKey(x))
            open_nodes_map.Add(x, new Dictionary<int, int>());
        open_nodes_map[x].Add(y, n0.getPriority());


        while(!pq[pqi].empty()) {
            // get the current node w/ the highest priority
            // from the list of open nodes
            n0 = new node(pq[pqi].top().getxPos(), pq[pqi].top().getyPos(),
                            pq[pqi].top().getLevel(), pq[pqi].top().getPriority());

            x = n0.getxPos();
            y = n0.getyPos();

            pq[pqi].pop(); // remove the node from the open list
            if(!open_nodes_map.ContainsKey(x))
                open_nodes_map.Add(x, new Dictionary<int, int>());

            if(!open_nodes_map[x].ContainsKey(y))
                open_nodes_map[x].Add(y, 0);
            open_nodes_map[x][y] = 0;


            // mark it on the closed nodes map



            if(!closed_nodes_map.ContainsKey(x))
                closed_nodes_map.Add(x, new Dictionary<int, int>());
            if(!closed_nodes_map[x].ContainsKey(y))
                closed_nodes_map[x].Add(y, 1);
            closed_nodes_map[x][y] = 1;



            // quit searching when the goal state is reached
            //if((*n0).estimate(xFinish, yFinish) == 0)

            if(x == xFinish && y == yFinish) {
                // generate the path from finish to start
                // by following the directions
                string path = "";
                while(!(x == xStart && y == yStart)) {

                    if(!dir_map.ContainsKey(x))
                        dir_map.Add(x, new Dictionary<int, int>());
                    if(!dir_map[x].ContainsKey(y))
                        dir_map[x].Add(y, 0);

                    j = dir_map[x][y];
                    c = (j + dir / 2) % dir;
                    path = c + path;
                    x += dx[j];
                    y += dy[j];
                }

                // empty the leftover nodes
                //while(!pq[pqi].empty()) pq[pqi].pop();
                /// No need to, object is local. Let STD handle it.
                return get_list_of_ubication_of_a_string(path);
            }

            // generate moves (child nodes) in all possible directions
            for(i = 0; i < dir; ++i) {
                xdx = x + dx[i]; ydy = y + dy[i];

                if(!closed_nodes_map.ContainsKey(xdx))
                    closed_nodes_map.Add(xdx, new Dictionary<int, int>());
                if(!closed_nodes_map[xdx].ContainsKey(ydy))
                    closed_nodes_map[xdx].Add(ydy, 0);

                if(!open_nodes_map.ContainsKey(xdx))
                    open_nodes_map.Add(xdx, new Dictionary<int, int>());
                if(!open_nodes_map[xdx].ContainsKey(ydy))
                    open_nodes_map[xdx].Add(ydy, 0);

                if(!dir_map.ContainsKey(xdx))
                    dir_map.Add(xdx, new Dictionary<int, int>());
                if(!dir_map[xdx].ContainsKey(ydy))
                    dir_map[xdx].Add(ydy, 0);


                if(!(/*xdx < lower_x_bound *//*|| xdx > upper_x_bound - 1 *//*We have unlimited size*//*|| ydy < lower_y_bound *//*|| ydy > upper_y_bound - 1*//*Unlimited size ||*/
                    collision(xdx, ydy) == true
                    || closed_nodes_map[xdx][ydy] == 1)) {

                    // generate a child node
                    m0 = new node(xdx, ydy, n0.getLevel(),
                                    n0.getPriority());
                    m0.nextLevel(i);
                    m0.updatePriority(xFinish, yFinish);

                    // if it is not in the open list then add into that

                    if(open_nodes_map[xdx][ydy] == 0) {

                        open_nodes_map[xdx][ydy] = m0.getPriority();
                        pq[pqi].push(m0);
                        // mark its parent node direction

                        dir_map[xdx][ydy] = (i + dir / 2) % dir;

                    } else if(open_nodes_map[xdx][ydy] > m0.getPriority()) {

                        // update the priority info
                        open_nodes_map[xdx][ydy] = m0.getPriority();
                        // update the parent direction info
                        dir_map[xdx][ydy] = (i + dir / 2) % dir;

                        // replace the node
                        // by emptying one pq to the other one
                        // except the node to be replaced will be ignored
                        // and the new node will be pushed in instead
                        while(!(pq[pqi].top().getxPos() == xdx &&
                                pq[pqi].top().getyPos() == ydy)) {
                            pq[1 - pqi].push(pq[pqi].top());
                            pq[pqi].pop();
                        }
                        pq[pqi].pop(); // remove the wanted node

                        // empty the larger size pq to the smaller one
                        if(pq[pqi].size() > pq[1 - pqi].size())
                            pqi = 1 - pqi;
                        while(!pq[pqi].empty()) {
                            pq[1 - pqi].push(pq[pqi].top());
                            pq[pqi].pop();
                        }
                        pqi = 1 - pqi;
                        pq[pqi].push(m0); // add the better node instead

                    }
                }

            } // Possible child nodes in all directions
        } // while pq is not empty.
        return get_list_of_ubication_of_a_string(""); // no route found
    }
}


public class node {
    int dir = 8;
    // current position
    int xPos;
    int yPos;
    // total distance already travelled to reach the node
    int level;
    // priority=level+remaining distance estimate
    int priority;  // smaller: higher priority



    public node(int xp, int yp, int d, int p) {
        xPos = xp;
        yPos = yp;
        level = d;
        priority = p;
    }

    public int getxPos() { return xPos; }
    public int getyPos() { return yPos; }
    public int getLevel() { return level; }
    public int getPriority() { return priority; }

    public void updatePriority(int xDest, int yDest) {
        priority = level + estimate(xDest, yDest) * 10; //A*
    }

    // give better priority to going strait instead of diagonally
    public void nextLevel(int i) {
        level += (dir == 8 ? (i % 2 == 0 ? 10 : 14) : 10);
    }

    // Estimation function for the remaining distance to the goal.
    public int estimate(int xDest, int yDest) {
        int xd, yd, d;
        xd = xDest - xPos;
        yd = yDest - yPos;

        // Euclidian Distance
        //d = static_cast<int>(std::sqrt(xd * xd + yd * yd));

        // Manhattan distance
        d = Math.Abs(xd) + Math.Abs(yd);

        // Chebyshev distance
        //d = std::max(std::abs(xd), std::abs(yd));

        return d;
    }


    public static bool operator <(node t, node rhs) {
        return t.getPriority() > rhs.getPriority();
    }
    public static bool operator >(node t, node rhs) {
        return t.getPriority() < rhs.getPriority();
    }



}
public class priority_queue {
    List<node> objects = new List<node>();
    void ordenar() {
        /**//**//**//**/
        node temp;
        for(int i = 1; i < objects.Count; i++) {
            for(int j = 0; j < objects.Count - 1; j++) {
                if(objects[j] > objects[j + 1]) {
                    temp = objects[j];
                    objects[j] = objects[j + 1];

                    objects[j + 1] = temp;
                }
            }
        }
        /**//**//**//**/

    }
    public void push(node o) {
        objects.Add(o);
        ordenar();
    }
    public node top() {
        return objects.Last();
    }
    public void pop() {
        objects.Remove(objects.Last());
        ordenar();
    }
    public bool empty() {
        return objects.Count == 0;
    }
    public int size() {
        return objects.Count;
    }
}


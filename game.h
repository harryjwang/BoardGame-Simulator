// define your classes here...

class LinkedList{

    public: 
        LinkedList();
        ~LinkedList(); 

        int getNumChildrenPlaying();

        void spawnCharacter(double x_value, double y_value);
        void updateCoordinates(double t);
        void lunchTime();
        void childrenPlayingCount();
        void allPlayerLocations(double distance);
        void gameOver();

        

    private:

        class Node{

            public:
                Node(double x_coord, double y_coord, Node *next);
            
                double get_x_coord();
                double get_y_coord();

                double set_x_coord(double x);
                double set_y_coord(double y);   

                Node *get_next();
                Node *set_next(Node *updatedNext);

            private:

                double x_coordinate{};
                double y_coordinate{};

                Node *next{};
        };

        Node *head;
        int numChildrenPlaying{};  
};



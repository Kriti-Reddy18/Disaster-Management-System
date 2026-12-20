#include<iostream>
#include<limits>
using namespace std;

#define MAX 10
#define INF 9999

// ---------- CLEAN INPUT ----------
int getInt(string msg)
{
        int x;

        while(true)
        {
                cout<<msg;
                cin>>x;

                if(cin.fail())
                {
                        cout<<"Invalid input. Enter number only.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                else
                {
                        return x;
                }
        }
}

string getString(string msg)
{
        string s;
        cout<<msg;
        cin>>s;
        return s;
}

class DisasterSystem
{
        struct Resource
        {
                string name;
                Resource *next;
        };

        struct Edge
        {
                int dest;
                int weight;
                Edge *next;
        };

        struct Location
        {
                string name;
                Edge *head;
                Resource *res;
        };

        struct Emergency
        {
                int priority;
                string loc;
                Emergency *left;
                Emergency *right;
        };

        Location city[MAX];
        int locationCount;
        Emergency *root;

public:

        DisasterSystem()
        {
                locationCount = 0;
                root = NULL;
        }

        // ---------- GRAPH ----------
        void addLocation(string name)
        {
                if(locationCount >= MAX)
                {
                        cout<<"Maximum locations reached\n";
                        return;
                }

                city[locationCount].name = name;
                city[locationCount].head = NULL;
                city[locationCount].res = NULL;
                locationCount++;
        }

        void addEdge(int s,int d,int w)
        {
                if(s<0 || s>=locationCount || d<0 || d>=locationCount)
                {
                        cout<<"Invalid location index\n";
                        return;
                }

                Edge *p = new Edge;
                p->dest = d;
                p->weight = w;
                p->next = city[s].head;
                city[s].head = p;

                Edge *q = new Edge;
                q->dest = s;
                q->weight = w;
                q->next = city[d].head;
                city[d].head = q;
        }

        void displayGraph()
        {
                for(int i=0;i<locationCount;i++)
                {
                        cout<<i<<"("<<city[i].name<<") -> ";
                        Edge *temp = city[i].head;

                        while(temp != NULL)
                        {
                                cout<<city[temp->dest].name<<"("<<temp->weight<<") ";
                                temp = temp->next;
                        }
                        cout<<endl;
                }
        }

        // ---------- LINKED LIST ----------
        void addResource(int loc,string r)
        {
                if(loc<0 || loc>=locationCount)
                {
                        cout<<"Invalid location\n";
                        return;
                }

                Resource *p = new Resource;
                p->name = r;
                p->next = city[loc].res;
                city[loc].res = p;
        }

        void showResources(int loc)
        {
                if(loc<0 || loc>=locationCount)
                {
                        cout<<"Invalid location\n";
                        return;
                }

                Resource *temp = city[loc].res;

                if(temp == NULL)
                {
                        cout<<"No resources\n";
                        return;
                }

                while(temp != NULL)
                {
                        cout<<temp->name<<" -> ";
                        temp = temp->next;
                }
                cout<<"NULL\n";
        }

        // ---------- TREE ----------
        Emergency* insertEmergency(Emergency *r,int p,string l)
        {
                if(r == NULL)
                {
                        Emergency *t = new Emergency;
                        t->priority = p;
                        t->loc = l;
                        t->left = t->right = NULL;
                        return t;
                }

                if(p < r->priority)
                        r->left = insertEmergency(r->left,p,l);
                else
                        r->right = insertEmergency(r->right,p,l);

                return r;
        }

        void addEmergency(int p,string l)
        {
                root = insertEmergency(root,p,l);
        }

        void showEmergencies(Emergency *r)
        {
                if(r != NULL)
                {
                        showEmergencies(r->left);
                        cout<<"Priority: "<<r->priority<<" Location: "<<r->loc<<endl;
                        showEmergencies(r->right);
                }
        }

        void displayEmergencies()
        {
                if(root == NULL)
                {
                        cout<<"No emergencies\n";
                        return;
                }

                showEmergencies(root);
        }

        // ---------- DIJKSTRA ----------
        void dijkstra(int s,int d)
        {
                if(s<0 || s>=locationCount || d<0 || d>=locationCount)
                {
                        cout<<"Invalid location index\n";
                        return;
                }

                int dist[MAX], visited[MAX], parent[MAX];

                for(int i=0;i<locationCount;i++)
                {
                        dist[i] = INF;
                        visited[i] = 0;
                        parent[i] = -1;
                }

                dist[s] = 0;

                for(int i=0;i<locationCount-1;i++)
                {
                        int u = -1, min = INF;

                        for(int j=0;j<locationCount;j++)
                        {
                                if(!visited[j] && dist[j] < min)
                                {
                                        min = dist[j];
                                        u = j;
                                }
                        }

                        if(u == -1) break;

                        visited[u] = 1;

                        Edge *temp = city[u].head;

                        while(temp != NULL)
                        {
                                int v = temp->dest;
                                int w = temp->weight;

                                if(!visited[v] && dist[u] + w < dist[v])
                                {
                                        dist[v] = dist[u] + w;
                                        parent[v] = u;
                                }

                                temp = temp->next;
                        }
                }

                if(dist[d] == INF)
                {
                        cout<<"No path exists\n";
                        return;
                }

                cout<<"Shortest Distance: "<<dist[d]<<endl;

                int path[MAX], k = 0;
                int cur = d;

                while(cur != -1)
                {
                        path[k++] = cur;
                        cur = parent[cur];
                }

                cout<<"Path: ";
                for(int i=k-1;i>=0;i--)
                {
                        cout<<city[path[i]].name;
                        if(i != 0) cout<<" -> ";
                }
                cout<<endl;

                cout<<"Dispatching resource to "<<city[d].name<<endl;
        }
};

int main()
{
        DisasterSystem ds;
        int ch;

        do
        {
                cout<<"\n====================================\n";
                cout<<"   DISASTER MANAGEMENT SYSTEM\n";
                cout<<"====================================\n";
                cout<<"1. Add Location\n";
                cout<<"2. Connect Locations\n";
                cout<<"3. Display Map\n";
                cout<<"4. Add Resource\n";
                cout<<"5. Show Resources\n";
                cout<<"6. Add Emergency\n";
                cout<<"7. Show Emergencies\n";
                cout<<"8. Find Shortest Path\n";
                cout<<"9. Exit\n";
                cout<<"====================================\n";

                ch = getInt("Enter your choice: ");

                switch(ch)
                {
                        case 1:
                        {
                                string name = getString("Enter location name: ");
                                ds.addLocation(name);
                                break;
                        }

                        case 2:
                        {
                                int s = getInt("Enter source index: ");
                                int d = getInt("Enter destination index: ");
                                int w = getInt("Enter distance: ");
                                ds.addEdge(s,d,w);
                                break;
                        }

                        case 3:
                        {
                                ds.displayGraph();
                                break;
                        }

                        case 4:
                        {
                                int loc = getInt("Enter location index: ");
                                string r = getString("Enter resource: ");
                                ds.addResource(loc,r);
                                break;
                        }

                        case 5:
                        {
                                int loc = getInt("Enter location index: ");
                                ds.showResources(loc);
                                break;
                        }

                        case 6:
                        {
                                int p = getInt("Enter priority: ");
                                string l = getString("Enter location: ");
                                ds.addEmergency(p,l);
                                break;
                        }

                        case 7:
                        {
                                ds.displayEmergencies();
                                break;
                        }

                        case 8:
                        {
                                int s = getInt("Enter source index: ");
                                int d = getInt("Enter destination index: ");
                                ds.dijkstra(s,d);
                                break;
                        }

                        case 9:
                        {
                                cout<<"Exiting system...\n";
                                break;
                        }

                        default:
                        {
                                cout<<"Invalid choice. Try again.\n";
                        }
                }

        } while(ch != 9);

        return 0;
}

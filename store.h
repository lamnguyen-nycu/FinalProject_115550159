#ifndef store_h
#define store_h

typedef struct Batch
{
    int id;
    int quantity;
    int unit_cost;
    struct Batch *next;
}Batch;

typedef struct Product
{
    char id[16];
    char name[32];
    int price;
    Batch *first;
    Batch *last;
    struct Product *next;
}Product;

typedef struct CartItem
{
    Product *products;
    int quantity;
    struct CartItem *next;
}CartItem;

typedef struct Cart{
    char id[16];
    CartItem*items;
    struct Cart*next;
}Cart;

typedef struct Promo{
    int  state;     //0 =no promo 1= promo
    char a[16];       
    int  n;           
    char b[16];     
    int  p; 
}Promo;

typedef struct Store{
    Product *products;
    Cart *carts;
    Promo promo;
    int next_batch_id;
    int revenue,cogs,gift_cost;
}Store;

void inside(Store *store);
Product *find_product(Store *store, const char *id);
int price(Store *store, const char *id, int price);
int import(Store *store, const char *filename);
void set_promo(Store *store, const char *a, int n, const char *b, int p);
Cart *create_cart(Store *store, const char *id);
int add_cart(Store *store, const char *cart_id, const char *product_id, int quantity);
void checkout(Store *store, const char *cart_id);
void query(Store *store, const char *id);
void report(Store *store);
int save_store(Store *store, const char *filename);
int load_store(Store *store, const char *filename);
void close_cart(Store *store, Cart *target);
void free_products(Store *store);
#endif
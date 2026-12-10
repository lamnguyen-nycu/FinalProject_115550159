#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "store.h"


void inside(Store *store)
{
    store->products = NULL;
    store->carts = NULL;
    store->promo.state=0;
    store->next_batch_id=1;
    store->cogs=0;
    store->gift_cost=0;
    store->revenue=0;
}

Product *find_product(Store *store, const char *id){
    Product *product = store->products;
    while(product!=NULL){
        if(strcmp(product->id,id)==0){
            return product;
        }
        else product=product->next;
    }return NULL;
}

Product *create_product(Store *store, const char *id, const char *name){
    Product *product=malloc(sizeof(Product));
    if(product==NULL){
        return NULL;
    }else{
        strcpy(product->id,id);
        strcpy(product->name,name);
        product->price=-1;
        product->first=NULL;
        product->last=NULL;
        Product *current = store->products;  // at the start
        Product *previous = NULL;     
        while(current!=NULL&&strcmp(current->id,id)<0){
            previous=current;
            current=current->next;}
        product->next = current;
        if(previous==NULL){
            store->products=product;
         } else{
            previous->next=product;
        }
        return product;
    }
}

Batch *add_batch(Store *store, Product *product, int quantity, int unit_cost){
    Batch *batch=malloc(sizeof(Batch));
    if(batch==NULL){
        return NULL;
    }else{
        batch->quantity=quantity;
        batch->unit_cost=unit_cost;
        batch->next=0;
        batch->id=store->next_batch_id;
        store->next_batch_id+=1;
        if(product->last==NULL){
        product->first=batch;
        
        }else{
        product->last->next=batch;
        }
        product->last=batch;
        return batch;
    }
}
//return-1 if cannot open
int import(Store *store, const char *filename){
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }
    char line[131];
    int count =0;
    while (fgets(line, sizeof(line), file) != NULL){
        char *id_split = strstr(line, "###");
        char *name_split = strstr(line, "@@@");
        char *quantity_split = strstr(line, "&&&");
        char *id = line;
        char *name = id_split + 3;

        *id_split = '\0';
        *name_split = '\0';  //chuyen tat ca ky hieu thanh \0
        *quantity_split = '\0';

        int quantity = atoi(name_split + 3);
        int unit_cost = atoi(quantity_split + 3);

        Product *product=find_product(store,id);
        if(product==NULL){
            product=create_product(store,id,name);
        }
        if (product != NULL && add_batch(store, product, quantity, unit_cost) != NULL) {
            count++;
        }
    }
    fclose(file);
    return count;
}

int price(Store *store, const char *id, int price){
    Product*product=find_product(store,id);
    if(product==NULL){
        return 0;
    }else{
        product->price=price;
    }
    return 1;
}

int stock_quantity(Product *product){
    int total=0;
    Batch*batch=product->first;
    while(batch!=NULL){
        total += batch->quantity;
        batch = batch->next;
    }return total;
}

void query(Store *store, const char *id){
    Product *product=find_product(store,id);
    if(product==NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }else{
        int quantity =stock_quantity(product);
        if (product->price == -1) {
        printf("QUERY %s %s price=none stock=%d\n",product->id, product->name, quantity);
        }else {
        printf("QUERY %s %s price=%d stock=%d\n",product->id, product->name, product->price, quantity);
        }
    }
     for (Batch *batch = product->first; batch != NULL; batch = batch->next) {
        printf("  #%d qty=%d cost=%d\n", batch->id,
               batch->quantity, batch->unit_cost);
    }
}

int stock_value(Product *product){
    int total=0;
    Batch*batch=product->first;
    while(batch!=NULL){
        total += batch->quantity*batch->unit_cost;
        batch = batch->next;
    }return total;
}

void report(Store *store){
    Product *product=store->products;
    printf("REPORT\n");
    while(product!=NULL){
        int quantity=stock_quantity(product);
        if(quantity>0){
            printf("  %s stock=%d value=%d\n", product->id, quantity, stock_value(product));
           }
        product=product->next;
    }
    printf("REVENUE %d\n",store->revenue);
    printf("COGS %d\n",store->cogs);
    printf("GIFTCOST %d\n",store->gift_cost);
    int profit=store->revenue-store->cogs-store->gift_cost;
    printf("PROFIT %d\n",profit);
}

void free_batches(Product *product){
    while(product->first!=NULL){
        Batch*temp=product->first;
        product->first = temp->next;
        free(temp);
    }
    product->last=NULL;
}

void free_products(Store *store){
    while(store->products!=NULL){
        Product*temp=store->products;
        store->products=temp->next;
        free_batches(temp);
        free(temp);
    }
}

Cart *create_cart(Store *store, const char *id){
    Cart *cart=malloc(sizeof(Cart));
    if(cart==NULL){
        return NULL;
    }else{
        strcpy(cart->id,id);
        cart->items=NULL;
        cart->next=store->carts;
        store->carts=cart;
    }
    return cart;
}

Cart *find_cart(Store *store, const char *id){
    Cart*cart=store->carts;
    while(cart!=NULL){
        if(strcmp(cart->id,id)==0){
            return cart;
        }
        else cart=cart->next;
    }return NULL;
}

int add_cart(Store *store, const char *cart_id, const char *product_id, int quantity){
    Cart *cart=find_cart(store,cart_id);
    if(cart==NULL){
        return -1;
    }
    Product*product=find_product(store,product_id);
    if(product==NULL){
        return -2;
    }
    CartItem*item=cart->items;
    CartItem *previous = NULL;
    while(item!=NULL){
        if(item->products==product){
            item->quantity += quantity;
            return item->quantity;
            }
    
        if(strcmp(item->products->id, product_id) > 0){
            break;
            }else{
            previous=item;
            item=item->next;
        }
    }
    CartItem *new_item = malloc(sizeof(CartItem));
    if (new_item == NULL) {
        return -3;
    }

    new_item->products = product;
    new_item->quantity = quantity;
    new_item->next = item;

    if(previous==NULL){
        cart->items=new_item;
    }else{
        previous->next=new_item;
    }return quantity;
}

void free_cart_items(Cart *cart){
    while(cart->items!=NULL){
        CartItem*temp=cart->items;
        cart->items = temp->next;
        free(temp);
    }
}

void close_cart(Store *store, Cart *target)
{
    Cart *current = store->carts;
    Cart *previous = NULL;
    while (current != NULL && current != target) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) {
        return;
    }
    if (previous == NULL) {
        store->carts = current->next;
    } else {
        previous->next = current->next;
    }

    free_cart_items(current);
    free(current);
}

int take_stock(Product *product, int quantity){
    int cost=0;
    while(quantity>0){
        Batch*batch=product->first;
        int take = quantity;
        if (batch->quantity < take) {
        take = batch->quantity;
        }
        cost+=take*batch->unit_cost;
        quantity-=take;
        batch->quantity-=take;
        if(batch->quantity==0){
            product->first=batch->next;
            free(batch);
        }if(product->first==NULL){
            product->last=NULL;
        }
    }
    return cost;
}

int give_gifts(Store *store, int needed)
{
    int given = 0;
    int cost = 0;

    while (given < needed) {
        Product *best = NULL;
        int best_margin = 0;

        for (Product *p = store->products; p != NULL; p = p->next) {
            if (p->price == -1 || p->first == NULL) {
                continue;
            }

            int margin = p->price - p->first->unit_cost;
            if (best == NULL || margin < best_margin) {
                best = p;
                best_margin = margin;
            }
        }

        if (best == NULL) {
            break;
        }

        int unit_cost = take_stock(best, 1);
        printf("GIFT %s @%d\n", best->id, unit_cost);
        cost += unit_cost;
        given++;
    }

    if (given == 0) {
        puts("GIFT none");
    }
    if (given < needed) {
        printf("GIFT_SHORT %d\n", needed - given);
    }

    return cost;
}

void checkout(Store *store, const char *cart_id)
{
    Cart *cart = find_cart(store, cart_id);
    if (cart == NULL) {
        puts("ERR NO_CART");
        return;
    }

    int promotion = 0;
    for (CartItem *item = cart->items; item != NULL; item = item->next) {
        Product *product = item->products;

        if (product->price == -1) {
            puts("ERR NO_PRICE");
            close_cart(store, cart);
            return;
        }
        if (stock_quantity(product) < item->quantity) {
            printf("ERR INSUFFICIENT %s\n", product->id);
            close_cart(store, cart);
            return;
        }

        if (store->promo.state &&
            strcmp(product->id, store->promo.a) == 0 &&
            item->quantity >= store->promo.n) {
            promotion = 1;
        }
    }
    int total = 0;
    int cost = 0;
    printf("RECEIPT %s\n", cart_id);

    for (CartItem *item = cart->items; item != NULL; item = item->next) {
        Product *product = item->products;
        int subtotal = product->price * item->quantity;

        printf("  %s x%d @%d", product->id, item->quantity, product->price);

        if (promotion && strcmp(product->id, store->promo.b) == 0) {
            int percent = store->promo.p;
            subtotal = (subtotal * percent + 50) / 100;
            printf(" *%d%%", percent);
        }

        printf(" = %d\n", subtotal);
        total += subtotal;
        cost += take_stock(product, item->quantity);
    }

    printf("TOTAL %d\nCOST %d\n", total, cost);
    int gift_cost = give_gifts(store, total / 1000);

    printf("PROFIT %d\n", total - cost - gift_cost);
    store->revenue += total;
    store->cogs += cost;
    store->gift_cost += gift_cost;
    close_cart(store, cart);
}
void set_promo(Store *store, const char *a, int n, const char *b, int p){
    strcpy(store->promo.a,a);
    strcpy(store->promo.b,b);
    store->promo.n = n;
    store->promo.p = p;
    store->promo.state = 1;
}

int save_store(Store *store, const char *filename){
    FILE *file = fopen(filename, "w");
    if (file == NULL) return 0;

    int count = 0;
    for (Product *product = store->products; product != NULL; product = product->next) {
    count++;
    }   
    fprintf(file, "NEXT_BATCH %d\n", store->next_batch_id);
    fprintf(file, "PRODUCTS %d\n", count);  
    for (Product *product = store->products; product != NULL; product = product->next) {
    fprintf(file, "%s %d\n", product->id, product->price);
    fprintf(file, "%s\n", product->name);
    }
    fprintf(file, "PROMO %d\n", store->promo.state);

    if (store->promo.state == 1) {
    fprintf(file, "%s %d %s %d\n",
            store->promo.a, store->promo.n,
            store->promo.b, store->promo.p);
    }

    fprintf(file, "TOTALS %d %d %d\n", store->revenue, store->cogs, store->gift_cost);

    int batch_count = 0;
    for (Product *product = store->products; product != NULL; product = product->next) {
        for (Batch *batch = product->first; batch != NULL; batch = batch->next) {
            batch_count++;
        }
    }
    fprintf(file, "BATCHES %d\n", batch_count);
    for (Product *product = store->products; product != NULL; product = product->next) {
        for (Batch *batch = product->first; batch != NULL; batch = batch->next) {
            fprintf(file, "%s %d %d %d\n",product->id, batch->id, batch->quantity, batch->unit_cost);
        }
    }
    fclose(file);
    return 1;
}

int load_store(Store *store, const char *filename){
     FILE *file = fopen(filename, "r");
    if (file == NULL) return 0;
    int next_batch_id;
    char line[131];
    if (fgets(line, sizeof line, file) == NULL ||sscanf(line, "NEXT_BATCH %d", &next_batch_id) != 1) {
        fclose(file);
        return 0;
    }
    int product_count;
    if (fgets(line, sizeof line, file) == NULL ||sscanf(line, "PRODUCTS %d", &product_count) != 1) {
        fclose(file);
        return 0;
    }
    Store loaded = {0};
    inside(&loaded);

    for (int i = 0; i < product_count; i++) {
    char id[16];
    int saved_price;

    // doc id va gia
    if (fgets(line, sizeof line, file) == NULL ||sscanf(line, "%15s %d", id, &saved_price) != 2) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }

    // doc nguyen dong
    if (fgets(line, sizeof line, file) == NULL) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }
    line[strcspn(line, "\r\n")] = '\0';

    Product *product = create_product(&loaded, id, line);
    if (product == NULL) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }
    product->price = saved_price;
    }   
    int promo_state;
    if (fgets(line, sizeof line, file) == NULL ||sscanf(line, "PROMO %d", &promo_state) != 1) {
        free_products(&loaded);
        fclose(file);
        return 0;}
    if (promo_state == 1) {
    char a[16], b[16];
    int n, p;

    if (fgets(line, sizeof line, file) == NULL ||
        sscanf(line, "%15s %d %15s %d", a, &n, b, &p) != 4) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }

    set_promo(&loaded, a, n, b, p);
    }

    if (fgets(line, sizeof line, file) == NULL ||sscanf(line, "TOTALS %d %d %d",&loaded.revenue, &loaded.cogs, &loaded.gift_cost) != 3) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }
    int batch_count;
    if (fgets(line, sizeof line, file) == NULL ||sscanf(line, "BATCHES %d", &batch_count) != 1) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }
    for (int i = 0; i < batch_count; i++) {
    char id[16];
    int batch_id, quantity, unit_cost;

    if (fgets(line, sizeof line, file) == NULL ||
        sscanf(line, "%15s %d %d %d", id, &batch_id, &quantity, &unit_cost) != 4) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }

    Product *product = find_product(&loaded, id);
    if (product == NULL) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }

    Batch *batch = add_batch(&loaded, product, quantity, unit_cost);
    if (batch == NULL) {
        free_products(&loaded);
        fclose(file);
        return 0;
    }

    batch->id = batch_id;
}

fclose(file);
loaded.next_batch_id = next_batch_id;

while (store->carts != NULL) {
    close_cart(store, store->carts);
}
free_products(store);

*store = loaded;
return 1;
}
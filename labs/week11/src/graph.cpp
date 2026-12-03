#include "graph.hpp"
#include <algorithm>
#include <stdexcept>
#include <limits>

namespace {
void validate(std::size_t u, std::size_t n) {
    if (u >= n) throw std::out_of_range("invalid vertex");
}

bool erase_one(std::vector<std::size_t>& a, std::size_t v) {
    auto it = std::find(a.begin(), a.end(), v);
    if (it == a.end()) return false;
    *it = a.back();
    a.pop_back();
    return true;
}
}

AdjacencyMatrixGraph::AdjacencyMatrixGraph(std::size_t n, bool directed)
    : n_(n), directed_(directed), matrix_() {
    if (n && n > std::numeric_limits<std::size_t>::max()/n)
        throw std::length_error("matrix dimensions overflow");
    matrix_.resize(n*n, 0);
}

std::size_t AdjacencyMatrixGraph::vertex_count() const noexcept { return n_; }

std::size_t AdjacencyMatrixGraph::edge_count() const noexcept { return edges_; }

void AdjacencyMatrixGraph::check(std::size_t u) const { validate(u,n_); }

AdjacencyListGraph::AdjacencyListGraph(std::size_t n, bool directed)
    : directed_(directed), adj_(n) {}

std::size_t AdjacencyListGraph::vertex_count() const noexcept { return adj_.size(); }

std::size_t AdjacencyListGraph::edge_count() const noexcept { return edges_; }

void AdjacencyListGraph::check(std::size_t u) const { validate(u,adj_.size()); }

bool AdjacencyMatrixGraph::has_edge(std::size_t u, std::size_t v) const {
    check(u); check(v);
    // TODO 1: Read row-major matrix cell.

    //u - source vertex
    //v - destination vertex
    //matrix is stored in a one-dimensional vector
    return matrix_[u * vertex_count() + v] != 0;  //Edge exists - true, edge does not exist - false

}

bool AdjacencyMatrixGraph::add_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    // TODO 2: Reject duplicate, set cell(s), increment logical edge count.
    //u - source vertex
    //v - destination vertex

    if(has_edge(u, v)){
        return false;
    }

    matrix_[u * vertex_count() + v] = 1; //Set the edge to 1, if currently it is 0

    if(!directed_){ //if it is not a directed graph
        matrix_[v *vertex_count() + u] = 1; //set the edge in the oppsite direction to 1 as well
    }

    edges_++; // Increase the count of edges.
    return true;
}

bool AdjacencyMatrixGraph::remove_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    // TODO 3: Clear cell(s) only when edge exists.

    if(!has_edge(u, v)){
        return false;
    }

    matrix_[u * vertex_count() + v] = 0;

    if(!directed_){
        matrix_[v * vertex_count() + u] = 0;
    }

    edges_--;
    return true;
}

std::vector<std::size_t> AdjacencyMatrixGraph::neighbors(std::size_t u) const {
    check(u);
    // TODO 4: Scan row in ascending vertex order.
    //u - source vertex

    std::vector<std::size_t> neighbor_vertices; //A vector or neighbor vertices

    for(std::size_t v = 0; v < vertex_count(); v++){ //For each vertex
        if(matrix_[u * vertex_count() + v] != 0){ // If an edge exists between the source vertex and the current one
            neighbor_vertices.push_back(v);
        }
    }

    return neighbor_vertices;
}

bool AdjacencyListGraph::has_edge(std::size_t u,std::size_t v) const {
    check(u); check(v);
    // TODO 5: Search adj_[u].
    //u - source vertex
    //v - destination vertex
    //adj_ is a vector of vectors

    for(std::size_t i = 0; i<adj_[u].size(); i++){ //For every added destination vertex edge for the source vertex
        if(adj_[u][i] == v){ //If an edge is added to the list of edges for the source vertex
            return true;
        }
    }

    return false;
}

bool AdjacencyListGraph::add_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    // TODO 6: No duplicates; add symmetric link when undirected; count once.
    //u - source vertex
    //v - destination vertex
    //adj_ is a vector of vectors

    if(has_edge(u, v)){ 
        return false;
    }

    adj_[u].push_back(v); // Add the destination vertice to the source vertex edge vector

    if(!directed_ && u != v){ //If it is not a directed graph, the source and destination vertices are not the same
        adj_[v].push_back(u); //Add the source vertice to the destination vertex edge vector as well
    }

    edges_++;
    return true;
}

bool AdjacencyListGraph::remove_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    // TODO 7: Remove from bucket(s) and decrement count once.
    if(!has_edge(u, v)){ 
        return false;
    }

    erase_one(adj_[u], v);

    if(!directed_ && u != v){ 
        erase_one(adj_[v], u);
    }

    edges_--;
    return true;
}

std::vector<std::size_t> AdjacencyListGraph::neighbors(std::size_t u) const {
    check(u);
    // TODO 8: Return sorted copy without exposing internal bucket.

    return adj_[u]; //A vector of source vertex's destination vertices
}

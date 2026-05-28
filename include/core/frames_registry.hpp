#pragma once

#include "astro/core/error.hpp"
#include <frames.hpp>

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace astro::core {

// ── FrameRegistry ─────────────────────────────────────────────────────────────
/// Singleton. Point d'entrée unique pour la gestion des repères.
///
/// Responsabilités :
///   - mapping int id ↔ std::string name
///   - encapsule un FrameGraph<EigenBackend> interne (topologie + stratégies)
///   - fournit des copies indépendantes du graphe aux propagateurs
///
/// Cycle de vie typique :
///   auto& reg = FrameRegistry::instance();
///   reg.register_frame(frame_ids::ICRF,  "ICRF");
///   reg.register_frame(frame_ids::ITRF,  "ITRF");
///   reg.add_frame("ITRF", "ICRF", BEphemerisRotation{...}, BConstantTranslation{...});
///   // puis dans chaque propagateur :
///   auto fg = reg.get_frame_graph();   // copie indépendante

class FrameRegistry {
public:
    using Backend = frames::EigenBackend;
    using FG      = FrameGraph<Backend>;

    // ── Singleton ─────────────────────────────────────────────────────────────
    [[nodiscard]] static FrameRegistry& instance() noexcept {
        static FrameRegistry reg;
        return reg;
    }

    // ── Mapping id ↔ name ─────────────────────────────────────────────────────

    /// Enregistre un frame (id, name). Idempotent si déjà enregistré à l'identique.
    /// @throws astro::core::AstroError en cas de conflit.
    void register_frame(int id, std::string name) {
        if (const auto it = id_to_name_.find(id); it != id_to_name_.end()) {
            if (it->second != name)
                throw astro::core::AstroError(
                    "FrameRegistry: id " + std::to_string(id)
                    + " already registered as \"" + it->second + "\"");
            return;
        }
        if (const auto it = name_to_id_.find(name); it != name_to_id_.end()) {
            if (it->second != id)
                throw astro::core::AstroError(
                    "FrameRegistry: name \"" + name
                    + "\" already registered with id "
                    + std::to_string(it->second));
            return;
        }
        name_to_id_[name] = id;
        id_to_name_[id]   = std::move(name);
    }

    [[nodiscard]] int id(std::string_view name) const {
        const auto it = name_to_id_.find(std::string(name));
        if (it == name_to_id_.end())
            throw astro::core::AstroError(
                "FrameRegistry: unknown frame \"" + std::string(name) + "\"");
        return it->second;
    }

    [[nodiscard]] const std::string& name(int id) const {
        const auto it = id_to_name_.find(id);
        if (it == id_to_name_.end())
            throw astro::core::AstroError(
                "FrameRegistry: unknown frame id " + std::to_string(id));
        return it->second;
    }

    [[nodiscard]] bool contains(std::string_view name) const noexcept {
        return name_to_id_.contains(std::string(name));
    }
    [[nodiscard]] bool contains(int id) const noexcept {
        return id_to_name_.contains(id);
    }

    // ── Délégation à FrameGraph ───────────────────────────────────────────────

    /// Ajoute un frame au graphe interne.
    /// Encapsule FrameGraph::add_frame(parent_id, rotation, translation).
    /// @param child_name   nom du frame enfant (doit être enregistré)
    /// @param parent_name  nom du frame parent (doit être enregistré)
    template <typename RotationType, typename TranslationType>
    int add_frame(std::string_view child_name,
                  std::string_view parent_name,
                  RotationType&&   rotation,
                  TranslationType&& translation)
    {
        const int child_id  = id(child_name);
        const int parent_id = id(parent_name);
        return fg_.add_frame(parent_id,
                             std::forward<RotationType>(rotation),
                             std::forward<TranslationType>(translation));
        (void)child_id;   // l'id est fourni par le registre, FrameGraph gère le sien
    }

    // ── Accès au graphe ───────────────────────────────────────────────────────

    /// Retourne une copie indépendante du FrameGraph.
    /// Chaque propagateur appelle get_frame_graph() à l'initialisation du solve.
    /// La copie est indépendante : update(t) n'affecte pas les autres copies.
    [[nodiscard]] FG get_frame_graph() const {
        return fg_;
    }

    // ── Réservé aux tests ─────────────────────────────────────────────────────
    void clear_for_testing() noexcept {
        id_to_name_.clear();
        name_to_id_.clear();
        fg_ = FG{};
    }

private:
    FrameRegistry() = default;

    std::unordered_map<int, std::string> id_to_name_;
    std::unordered_map<std::string, int> name_to_id_;
    FG                                   fg_;
};

// ── Ids et noms standards ─────────────────────────────────────────────────────
namespace frame_ids {
inline constexpr int ICRF       =  1;
inline constexpr int EME2000    =  2;
inline constexpr int ECLIPJ2000 =  3;
inline constexpr int ITRF93     = 10;
inline constexpr int IAU_EARTH  = 11;
inline constexpr int IAU_MOON   = 12;
inline constexpr int IAU_MARS   = 13;
inline constexpr int IAU_SUN    = 14;
} // namespace frame_ids

/// Enregistre les frames standards. Idempotent.
inline void register_standard_frames() {
    auto& reg = FrameRegistry::instance();
    reg.register_frame(frame_ids::ICRF,       "ICRF");
    reg.register_frame(frame_ids::EME2000,    "EME2000");
    reg.register_frame(frame_ids::ECLIPJ2000, "ECLIPJ2000");
    reg.register_frame(frame_ids::ITRF93,     "ITRF93");
    reg.register_frame(frame_ids::IAU_EARTH,  "IAU_EARTH");
    reg.register_frame(frame_ids::IAU_MOON,   "IAU_MOON");
    reg.register_frame(frame_ids::IAU_MARS,   "IAU_MARS");
    reg.register_frame(frame_ids::IAU_SUN,    "IAU_SUN");
}

} // namespace astro::core

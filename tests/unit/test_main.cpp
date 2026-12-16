#include "runway/core/SimulationClock.hpp"
#include "runway/core/Uuid.hpp"
#include "runway/physics/Aabb.hpp"
#include "runway/persistence/WorldSerializer.hpp"
#include "runway/settings/Settings.hpp"
#include "runway/simulation/Simulation.hpp"
#include "runway/ui/MenuController.hpp"
#include "runway/ui/MenuLayout.hpp"
#include "runway/world/BuildGrid.hpp"
#include "runway/world/World.hpp"

#include <chrono>
#include <exception>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string_view>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

runway::core::Uuid uuid(std::string_view value) {
    const auto parsed = runway::core::Uuid::parse(value);
    if (!parsed.has_value()) {
        throw std::runtime_error("Test fixture contains an invalid UUID");
    }
    return *parsed;
}

void test_clock_advances_fixed_steps() {
    runway::core::SimulationClock clock;
    const auto batch = clock.advance(std::chrono::milliseconds{100});

    require(batch.steps == 5U, "100 ms should produce five 60 Hz steps, capped at five");
    require(batch.interpolation_alpha >= 0.0, "Interpolation alpha must not be negative");
    require(batch.interpolation_alpha < 1.0, "Interpolation alpha must be below one");
}

void test_clock_ignores_negative_elapsed_time() {
    runway::core::SimulationClock clock;
    const auto batch = clock.advance(std::chrono::milliseconds{-10});

    require(batch.steps == 0U, "Negative elapsed time must not advance simulation");
    require(batch.interpolation_alpha == 0.0, "Negative elapsed time must leave no accumulator");
}

void test_simulation_counts_ticks() {
    runway::simulation::Simulation simulation;
    simulation.advance(std::chrono::milliseconds{50});

    require(simulation.tick_count() == 3U, "50 ms should advance three 60 Hz ticks");
}

void test_settings_round_trip() {
    const auto path = std::filesystem::temp_directory_path() /
        "project-runway-settings-test" / "settings.cfg";

    std::error_code error;
    std::filesystem::remove_all(path.parent_path(), error);

    runway::settings::Settings original;
    original.fullscreen = true;
    original.vsync = false;
    original.graphics_quality = runway::settings::GraphicsQuality::High;
    original.ui_scale = runway::settings::UiScale::Large;
    original.show_fps = false;

    require(original.save(path), "Settings should save to a writable path");

    const auto loaded = runway::settings::Settings::load(path);
    require(loaded.fullscreen, "Fullscreen should survive settings round trip");
    require(!loaded.vsync, "VSync should survive settings round trip");
    require(loaded.graphics_quality == runway::settings::GraphicsQuality::High,
            "Graphics quality should survive settings round trip");
    require(loaded.ui_scale == runway::settings::UiScale::Large,
            "UI scale should survive settings round trip");
    require(!loaded.show_fps, "FPS visibility should survive settings round trip");

    std::filesystem::remove_all(path.parent_path(), error);
}

void test_menu_navigation_and_settings() {
    using namespace runway;

    ui::MenuController menu;
    settings::Settings current;

    require(menu.screen() == ui::Screen::MainMenu, "Menu should start on main screen");

    menu.click(
        ui::layout::settings_button.x + 10.0F,
        ui::layout::settings_button.y + 10.0F,
        current
    );
    require(menu.screen() == ui::Screen::Settings, "Settings button should open settings");

    const auto action = menu.click(
        ui::layout::setting_vsync.x + 20.0F,
        ui::layout::setting_vsync.y + 20.0F,
        current
    );
    require(action == ui::UiAction::SettingsChanged, "Changing VSync should request apply/save");
    require(!current.vsync, "VSync setting should toggle");

    menu.click(
        ui::layout::settings_reset.x + 10.0F,
        ui::layout::settings_reset.y + 10.0F,
        current
    );
    require(current.vsync, "Restore defaults should restore VSync");

    menu.click(
        ui::layout::settings_back.x + 10.0F,
        ui::layout::settings_back.y + 10.0F,
        current
    );
    require(menu.screen() == ui::Screen::MainMenu, "Back should return to main menu");

    menu.click(
        ui::layout::new_campaign.x + 10.0F,
        ui::layout::new_campaign.y + 10.0F,
        current
    );
    require(menu.screen() == ui::Screen::CampaignPreview,
            "New campaign should open the campaign preview");
}

void test_uuid_parse_and_v6_generation() {
    using runway::core::Uuid;

    const auto parsed = Uuid::parse("1e000000-0000-6000-8000-000000000001");
    require(parsed.has_value(), "Canonical UUID should parse");
    require(parsed->version() == 6U, "Fixture must be UUID version 6");
    require(parsed->has_rfc4122_variant(), "Fixture must use the RFC UUID variant");
    require(parsed->to_string() == "1e000000-0000-6000-8000-000000000001",
            "UUID formatting should be canonical and lowercase");
    require(!Uuid::parse("not-a-uuid").has_value(), "Malformed UUID must be rejected");

    const Uuid generated = Uuid::generate_v6();
    require(generated.version() == 6U, "Generated identifier must be UUIDv6");
    require(generated.has_rfc4122_variant(), "Generated UUID must use the RFC variant");
    require(!generated.is_nil(), "Generated UUID must not be nil");
}

void test_aabb_geometry() {
    using runway::math::Vec3;
    using runway::physics::Aabb;

    const Aabb first{{0.0, 0.0, 0.0}, {10.0, 10.0, 10.0}};
    const Aabb overlapping{{9.0, 0.0, 0.0}, {15.0, 5.0, 5.0}};
    const Aabb adjacent{{10.0, 0.0, 0.0}, {20.0, 10.0, 10.0}};
    const Aabb outside{{11.0, 0.0, 0.0}, {20.0, 10.0, 10.0}};

    require(first.is_valid(), "Positive finite AABB should be valid");
    require(first.intersects(overlapping), "Overlapping AABBs should intersect");
    require(!first.intersects(adjacent), "Face-touching AABBs should not intersect");
    require(first.contains(Aabb{{1.0, 1.0, 1.0}, {9.0, 9.0, 9.0}}),
            "AABB should contain a smaller AABB");
    require(!first.contains(outside), "AABB should reject a partly outside AABB");

    const Vec3 dimensions = first.size();
    require(dimensions == Vec3{10.0, 10.0, 10.0}, "AABB size should be measured correctly");
}

void test_world_hierarchy_and_placement() {
    using namespace runway;

    const physics::Aabb world_bounds{{0.0, 0.0, 0.0}, {1000.0, 100.0, 1000.0}};
    world::World game_world{world_bounds};

    const auto plot_id = uuid("10000000-0000-6000-8000-000000000001");
    const auto building_id = uuid("10000000-0000-6000-8000-000000000002");
    const auto adjacent_building_id = uuid("10000000-0000-6000-8000-000000000003");
    const auto floor_id = uuid("10000000-0000-6000-8000-000000000004");
    const auto room_id = uuid("10000000-0000-6000-8000-000000000005");
    const auto rack_id = uuid("10000000-0000-6000-8000-000000000006");
    const auto server_id = uuid("10000000-0000-6000-8000-000000000007");
    const auto component_id = uuid("10000000-0000-6000-8000-000000000008");

    require(game_world.add_entity({
        plot_id,
        world::EntityKind::LandPlot,
        {{0.0, 0.0, 0.0}, {100.0, 30.0, 100.0}},
        std::nullopt,
        true
    }) == world::WorldError::None, "Land plot should be placed in the world");

    require(game_world.add_entity({
        building_id,
        world::EntityKind::Building,
        {{5.0, 0.0, 5.0}, {45.0, 20.0, 45.0}},
        plot_id,
        true
    }) == world::WorldError::None, "Building should be placed inside the land plot");

    require(game_world.add_entity({
        uuid("10000000-0000-6000-8000-000000000009"),
        world::EntityKind::Building,
        {{40.0, 0.0, 10.0}, {60.0, 20.0, 30.0}},
        plot_id,
        true
    }) == world::WorldError::Collision, "Overlapping buildings should be rejected");

    require(game_world.add_entity({
        adjacent_building_id,
        world::EntityKind::Building,
        {{45.0, 0.0, 5.0}, {80.0, 20.0, 45.0}},
        plot_id,
        true
    }) == world::WorldError::None, "Buildings may share a boundary without overlap");

    require(game_world.add_entity({
        floor_id,
        world::EntityKind::Floor,
        {{5.0, 0.0, 5.0}, {45.0, 20.0, 45.0}},
        building_id,
        true
    }) == world::WorldError::None, "Floor should belong to a building");

    require(game_world.add_entity({
        room_id,
        world::EntityKind::Room,
        {{5.0, 0.0, 5.0}, {45.0, 10.0, 45.0}},
        floor_id,
        true
    }) == world::WorldError::None, "Room should belong to a floor");

    require(game_world.add_entity({
        rack_id,
        world::EntityKind::Rack,
        {{5.0, 0.0, 5.0}, {10.0, 8.0, 10.0}},
        room_id,
        true
    }) == world::WorldError::None, "Rack should be placed inside a room");

    require(game_world.add_entity({
        server_id,
        world::EntityKind::Server,
        {{5.1, 0.1, 5.1}, {9.9, 7.9, 9.9}},
        rack_id,
        true
    }) == world::WorldError::None, "Server should be installed inside a rack");

    require(game_world.add_entity({
        component_id,
        world::EntityKind::HardwareComponent,
        {{5.2, 0.2, 5.2}, {6.0, 1.0, 6.0}},
        server_id,
        true
    }) == world::WorldError::None, "Hardware component should belong to a server");

    require(game_world.entity_count() == 8U,
            "Only successfully placed entities should be stored");
    require(game_world.find(server_id) != nullptr, "Placed server should be queryable");
    require(game_world.remove_entity(rack_id) == world::WorldError::HasChildren,
            "Parent cannot be removed while it contains a server");
    require(game_world.remove_entity(component_id) == world::WorldError::None,
            "Leaf component should be removable");
    require(game_world.remove_entity(server_id) == world::WorldError::None,
            "Server should be removable after its components");
}

void test_build_grid_coordinates_and_snapping() {
    using namespace runway;

    const world::BuildGrid grid{{0.0, 0.0, 0.0}, 0.5};
    require(grid.is_valid(), "Positive finite build grid should be valid");

    const auto cell = grid.cell_at({1.1, 2.26, -0.1});
    require(cell.has_value(), "Finite position should map to a grid cell");
    require(*cell == world::GridCell{2, 4, -1},
            "Grid cell coordinates should use floor semantics, including negatives");

    const auto cell_position = grid.cell_origin(*cell);
    require(cell_position.has_value(), "Grid cell should map back to world coordinates");
    require(*cell_position == math::Vec3{1.0, 2.0, -0.5},
            "Grid cell origin should use the configured 0.5 m step");

    const auto snapped = grid.snap_position({1.12, 2.26, -0.12});
    require(snapped.has_value(), "Finite position should snap to the grid");
    require(*snapped == math::Vec3{1.0, 2.5, 0.0},
            "Position should snap to the nearest grid intersection");

    const auto snapped_bounds = grid.snap_bounds({
        {0.1, 0.1, 0.1},
        {1.1, 1.1, 1.1}
    });
    require(snapped_bounds.has_value(), "Bounds should snap when dimensions remain positive");
    require(snapped_bounds->min == math::Vec3{0.0, 0.0, 0.0} &&
                snapped_bounds->max == math::Vec3{1.0, 1.0, 1.0},
            "Bounds should align to grid intersections");

    const world::BuildGrid invalid_grid{{0.0, 0.0, 0.0}, 0.0};
    require(!invalid_grid.snap_position({1.0, 1.0, 1.0}).has_value(),
            "Zero-size grid must reject snapping");
}

void test_world_save_load_round_trip() {
    using namespace runway;

    const auto root = std::filesystem::temp_directory_path() / "project-runway-world-test";
    const auto save_path = root / "world.rwdc";
    std::error_code error;
    std::filesystem::remove_all(root, error);

    world::World original{{{0.0, 0.0, 0.0}, {500.0, 60.0, 500.0}}};
    const auto plot_id = uuid("30000000-0000-6000-8000-000000000001");
    const auto building_id = uuid("30000000-0000-6000-8000-000000000002");
    const auto floor_id = uuid("30000000-0000-6000-8000-000000000003");

    require(original.add_entity({
        plot_id,
        world::EntityKind::LandPlot,
        {{0.0, 0.0, 0.0}, {100.0, 30.0, 100.0}},
        std::nullopt,
        true
    }) == world::WorldError::None, "Save fixture land plot should be valid");

    require(original.add_entity({
        building_id,
        world::EntityKind::Building,
        {{10.0, 0.0, 10.0}, {90.0, 20.0, 90.0}},
        plot_id,
        true
    }) == world::WorldError::None, "Save fixture building should be valid");

    require(original.add_entity({
        floor_id,
        world::EntityKind::Floor,
        {{10.0, 0.0, 10.0}, {90.0, 20.0, 90.0}},
        building_id,
        true
    }) == world::WorldError::None, "Save fixture floor should be valid");

    require(persistence::WorldSerializer::save(original, save_path) ==
                persistence::WorldSerializationError::None,
            "World should save successfully");

    const auto restored = persistence::WorldSerializer::load(save_path);
    require(restored.error == persistence::WorldSerializationError::None,
            "Saved world should load successfully");
    require(restored.world.has_value(), "Successful load should contain a world");
    require(restored.world->entity_count() == original.entity_count(),
            "Save/load should preserve the entity count");

    const auto* restored_building = restored.world->find(building_id);
    require(restored_building != nullptr, "Restored building should be queryable");
    require(restored_building->parent_id.has_value() &&
                *restored_building->parent_id == plot_id,
            "Save/load should preserve entity parent relationships");

    std::filesystem::remove_all(root, error);
}

void test_world_save_rejects_unknown_version() {
    const auto path = std::filesystem::temp_directory_path() /
        "project-runway-unknown-world-version.rwdc";

    {
        std::ofstream output(path, std::ios::binary | std::ios::trunc);
        const char header[] = {'R', 'W', 'D', 'C', 2, 0, 0, 0};
        output.write(header, static_cast<std::streamsize>(sizeof(header)));
    }

    const auto loaded = runway::persistence::WorldSerializer::load(path);
    require(loaded.error == runway::persistence::WorldSerializationError::UnsupportedVersion,
            "Unknown world save version must be rejected");

    std::error_code error;
    std::filesystem::remove(path, error);
}

void test_world_rejects_invalid_hierarchy_and_bounds() {
    using namespace runway;

    world::World game_world{{{0.0, 0.0, 0.0}, {100.0, 30.0, 100.0}}};
    const auto plot_id = uuid("20000000-0000-6000-8000-000000000001");
    const auto room_id = uuid("20000000-0000-6000-8000-000000000002");

    require(game_world.add_entity({
        plot_id,
        world::EntityKind::LandPlot,
        {{0.0, 0.0, 0.0}, {50.0, 20.0, 50.0}},
        std::nullopt,
        true
    }) == world::WorldError::None, "Land plot fixture should be valid");

    require(game_world.add_entity({
        room_id,
        world::EntityKind::Room,
        {{5.0, 0.0, 5.0}, {20.0, 5.0, 20.0}},
        plot_id,
        true
    }) == world::WorldError::InvalidHierarchy,
            "Room cannot be attached directly to a land plot");

    require(game_world.add_entity({
        uuid("20000000-0000-6000-8000-000000000003"),
        world::EntityKind::Building,
        {{40.0, 0.0, 40.0}, {60.0, 10.0, 60.0}},
        plot_id,
        true
    }) == world::WorldError::OutsideParentBounds,
            "Building must fit inside the land plot");

    require(game_world.add_entity({
        uuid("20000000-0000-6000-8000-000000000004"),
        world::EntityKind::Building,
        {{10.0, 0.0, 10.0}, {10.0, 10.0, 20.0}},
        plot_id,
        true
    }) == world::WorldError::InvalidBounds,
            "Zero-width building bounds must be rejected");

    require(game_world.add_entity({
        core::Uuid{},
        world::EntityKind::Building,
        {{1.0, 0.0, 1.0}, {5.0, 5.0, 5.0}},
        plot_id,
        true
    }) == world::WorldError::NilId, "Nil entity ID must be rejected");
}

} // namespace

int main() {
    try {
        test_clock_advances_fixed_steps();
        test_clock_ignores_negative_elapsed_time();
        test_simulation_counts_ticks();
        test_settings_round_trip();
        test_menu_navigation_and_settings();
        test_uuid_parse_and_v6_generation();
        test_aabb_geometry();
        test_world_hierarchy_and_placement();
        test_world_rejects_invalid_hierarchy_and_bounds();
        test_build_grid_coordinates_and_snapping();
        test_world_save_load_round_trip();
        test_world_save_rejects_unknown_version();
    } catch (const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All Project Runway unit tests passed.\n";
    return 0;
}

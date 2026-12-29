
mod sign_engine;

use sign_engine::{EngineAPI, EntityUUID, SignEngine};

#[unsafe(no_mangle)]
pub unsafe extern "C" fn sign_script_on_update(
    raw_api: *const EngineAPI,
    entity: EntityUUID,
    dt: f32,
)
{
    let Some(engine) = (unsafe{SignEngine::new(raw_api)}) else{
        return;
    };

    if engine.is_key_pressed(87)
    {
        println!("[Rust] Entity {} pressed W (dt: {:.4})", entity,dt);
        if let Some(mut transform) = engine.get_transform(entity) {
            transform.Translation.z += 5.0 * dt;
            engine.set_transform(entity, &transform);
        }
    }
    if engine.is_key_pressed(68)
    {
        println!("[Rust] Entity {} pressed D (dt: {:.4})", entity,dt);
         if let Some(mut transform) = engine.get_transform(entity) {
            transform.Translation.x += 5.0 * dt;
            engine.set_transform(entity, &transform);
        }
    }
    if engine.is_key_pressed(83)
    {
        println!("[Rust] Entity {} pressed S (dt: {:.4})", entity,dt);
         if let Some(mut transform) = engine.get_transform(entity) {
            transform.Translation.z -= 5.0 * dt;
            engine.set_transform(entity, &transform);
        }
    }
    if engine.is_key_pressed(65)
    {
        println!("[Rust] Entity {} pressed A (dt: {:.4})", entity,dt);
         if let Some(mut transform) = engine.get_transform(entity) {
            transform.Translation.x -= 5.0 * dt;
            engine.set_transform(entity, &transform);
        }
    }
}
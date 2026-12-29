#![allow(non_upper_case_globals)]
#![allow(non_camel_case_types)]
#![allow(non_snake_case)]
pub mod ffi
{
    include!(concat!(env!("OUT_DIR"), "/bindings.rs"));
}

pub use ffi::root::Sign::Internal::{EngineAPI, EntityUUID, TransformComponent};
#[unsafe(no_mangle)]
pub extern "C" fn hello()
{
    println!("Hello Rust World!");
}

pub struct SignEngine<'a>
{
    api: &'a EngineAPI,
}

impl<'a> SignEngine<'a>
{
    pub unsafe fn new(api: *const EngineAPI) -> Option<Self>
    {
        unsafe {api.as_ref()}.map(|api| Self{api})
    }

    pub fn is_key_pressed(&self, keycode: i32)-> bool
    {
        let Some(func) = self.api.is_key_pressed else
        {
            return false;
        };

        unsafe {func(keycode) }
    }

    pub fn get_transform(&self, entity: EntityUUID) -> Option<TransformComponent>
    {
        let func = self.api.get_transform?;
        let mut transform = TransformComponent::default();
        let ok = unsafe {func(self.api.scene, entity, &mut transform)};
        if ok
        {
            Some(transform)
        }
        else
        {
            None
        }
    }

    pub fn set_transform(&self, entity: EntityUUID, transform: &TransformComponent) -> bool
    {
        let Some(func) = self.api.set_transform else{
            return false;
        };

        unsafe{func(self.api.scene, entity, transform)}

    }
}
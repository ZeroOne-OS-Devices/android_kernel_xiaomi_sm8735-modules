/* Emulator only: stands in for synx-driver, which needs the shared memory of the SoC */
#include <linux/module.h>
int synx_external_callback(void);
int synx_external_callback(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_external_callback);
int synx_fence_release(void);
int synx_fence_release(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_fence_release);
int synx_fence_callback(void);
int synx_fence_callback(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_fence_callback);
int synx_bind(void);
int synx_bind(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_bind);
int synx_register_ops(void);
int synx_register_ops(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_register_ops);
int synx_deregister_ops(void);
int synx_deregister_ops(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_deregister_ops);
int synx_ipc_callback(void);
int synx_ipc_callback(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_ipc_callback);
int synx_columns(void);
int synx_columns(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_columns);
int synx_debug(void);
int synx_debug(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_debug);
int synx_initialize(void);
int synx_initialize(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_initialize);
int synx_uninitialize(void);
int synx_uninitialize(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_uninitialize);
int synx_create(void);
int synx_create(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_create);
int synx_release(void);
int synx_release(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_release);
int synx_release_n(void);
int synx_release_n(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_release_n);
int synx_signal(void);
int synx_signal(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_signal);
int synx_async_wait(void);
int synx_async_wait(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_async_wait);
int synx_recover(void);
int synx_recover(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_recover);
int synx_get_fence(void);
int synx_get_fence(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_get_fence);
int synx_import(void);
int synx_import(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_import);
int synx_get_status(void);
int synx_get_status(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_get_status);
int synx_merge(void);
int synx_merge(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_merge);
int synx_wait(void);
int synx_wait(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_wait);
int synx_cancel_async_wait(void);
int synx_cancel_async_wait(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_cancel_async_wait);
int synx_enable_resources(void);
int synx_enable_resources(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_enable_resources);
int synx_get(void);
int synx_get(void)
{
	return -ENODEV;
}
EXPORT_SYMBOL_GPL(synx_get);
MODULE_DESCRIPTION("Emulator only");
MODULE_LICENSE("GPL");

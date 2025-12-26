#include <QtQml/qqmlprivate.h>
#include <QtCore/qdir.h>
#include <QtCore/qurl.h>
#include <QtCore/qhash.h>
#include <QtCore/qstring.h>

namespace QmlCacheGeneratedCode {
namespace _0x5f_NodeCraftApp_qml_Main_qml { 
    extern const unsigned char qmlData[];
    extern const QQmlPrivate::AOTCompiledFunction aotBuiltFunctions[];
    const QQmlPrivate::CachedQmlUnit unit = {
        reinterpret_cast<const QV4::CompiledData::Unit*>(&qmlData), &aotBuiltFunctions[0], nullptr
    };
}
namespace _0x5f_NodeCraftApp_qml_NodeCraft_Constants_qml { 
    extern const unsigned char qmlData[];
    extern const QQmlPrivate::AOTCompiledFunction aotBuiltFunctions[];
    const QQmlPrivate::CachedQmlUnit unit = {
        reinterpret_cast<const QV4::CompiledData::Unit*>(&qmlData), &aotBuiltFunctions[0], nullptr
    };
}
namespace _0x5f_NodeCraftApp_qml_NodeCraft_EventListModel_qml { 
    extern const unsigned char qmlData[];
    extern const QQmlPrivate::AOTCompiledFunction aotBuiltFunctions[];
    const QQmlPrivate::CachedQmlUnit unit = {
        reinterpret_cast<const QV4::CompiledData::Unit*>(&qmlData), &aotBuiltFunctions[0], nullptr
    };
}
namespace _0x5f_NodeCraftApp_qml_NodeCraft_EventListSimulator_qml { 
    extern const unsigned char qmlData[];
    extern const QQmlPrivate::AOTCompiledFunction aotBuiltFunctions[];
    const QQmlPrivate::CachedQmlUnit unit = {
        reinterpret_cast<const QV4::CompiledData::Unit*>(&qmlData), &aotBuiltFunctions[0], nullptr
    };
}
namespace _0x5f_NodeCraftApp_qml_NodeCraftContent_App_qml { 
    extern const unsigned char qmlData[];
    extern const QQmlPrivate::AOTCompiledFunction aotBuiltFunctions[];
    const QQmlPrivate::CachedQmlUnit unit = {
        reinterpret_cast<const QV4::CompiledData::Unit*>(&qmlData), &aotBuiltFunctions[0], nullptr
    };
}
namespace _0x5f_NodeCraftApp_qml_NodeCraftContent_firstPage_qml { 
    extern const unsigned char qmlData[];
    extern const QQmlPrivate::AOTCompiledFunction aotBuiltFunctions[];
    const QQmlPrivate::CachedQmlUnit unit = {
        reinterpret_cast<const QV4::CompiledData::Unit*>(&qmlData), &aotBuiltFunctions[0], nullptr
    };
}
namespace _0x5f_NodeCraftApp_qml_NodeCraftContent_gameChoice_qml { 
    extern const unsigned char qmlData[];
    extern const QQmlPrivate::AOTCompiledFunction aotBuiltFunctions[];
    const QQmlPrivate::CachedQmlUnit unit = {
        reinterpret_cast<const QV4::CompiledData::Unit*>(&qmlData), &aotBuiltFunctions[0], nullptr
    };
}

}
namespace {
struct Registry {
    Registry();
    ~Registry();
    QHash<QString, const QQmlPrivate::CachedQmlUnit*> resourcePathToCachedUnit;
    static const QQmlPrivate::CachedQmlUnit *lookupCachedUnit(const QUrl &url);
};

Q_GLOBAL_STATIC(Registry, unitRegistry)


Registry::Registry() {
    resourcePathToCachedUnit.insert(QStringLiteral("/NodeCraftApp/qml/Main.qml"), &QmlCacheGeneratedCode::_0x5f_NodeCraftApp_qml_Main_qml::unit);
    resourcePathToCachedUnit.insert(QStringLiteral("/NodeCraftApp/qml/NodeCraft/Constants.qml"), &QmlCacheGeneratedCode::_0x5f_NodeCraftApp_qml_NodeCraft_Constants_qml::unit);
    resourcePathToCachedUnit.insert(QStringLiteral("/NodeCraftApp/qml/NodeCraft/EventListModel.qml"), &QmlCacheGeneratedCode::_0x5f_NodeCraftApp_qml_NodeCraft_EventListModel_qml::unit);
    resourcePathToCachedUnit.insert(QStringLiteral("/NodeCraftApp/qml/NodeCraft/EventListSimulator.qml"), &QmlCacheGeneratedCode::_0x5f_NodeCraftApp_qml_NodeCraft_EventListSimulator_qml::unit);
    resourcePathToCachedUnit.insert(QStringLiteral("/NodeCraftApp/qml/NodeCraftContent/App.qml"), &QmlCacheGeneratedCode::_0x5f_NodeCraftApp_qml_NodeCraftContent_App_qml::unit);
    resourcePathToCachedUnit.insert(QStringLiteral("/NodeCraftApp/qml/NodeCraftContent/firstPage.qml"), &QmlCacheGeneratedCode::_0x5f_NodeCraftApp_qml_NodeCraftContent_firstPage_qml::unit);
    resourcePathToCachedUnit.insert(QStringLiteral("/NodeCraftApp/qml/NodeCraftContent/gameChoice.qml"), &QmlCacheGeneratedCode::_0x5f_NodeCraftApp_qml_NodeCraftContent_gameChoice_qml::unit);
    QQmlPrivate::RegisterQmlUnitCacheHook registration;
    registration.structVersion = 0;
    registration.lookupCachedQmlUnit = &lookupCachedUnit;
    QQmlPrivate::qmlregister(QQmlPrivate::QmlUnitCacheHookRegistration, &registration);
}

Registry::~Registry() {
    QQmlPrivate::qmlunregister(QQmlPrivate::QmlUnitCacheHookRegistration, quintptr(&lookupCachedUnit));
}

const QQmlPrivate::CachedQmlUnit *Registry::lookupCachedUnit(const QUrl &url) {
    if (url.scheme() != QLatin1String("qrc"))
        return nullptr;
    QString resourcePath = QDir::cleanPath(url.path());
    if (resourcePath.isEmpty())
        return nullptr;
    if (!resourcePath.startsWith(QLatin1Char('/')))
        resourcePath.prepend(QLatin1Char('/'));
    return unitRegistry()->resourcePathToCachedUnit.value(resourcePath, nullptr);
}
}
int QT_MANGLE_NAMESPACE(qInitResources_qmlcache_NodeCraftApp)() {
    ::unitRegistry();
    return 1;
}
Q_CONSTRUCTOR_FUNCTION(QT_MANGLE_NAMESPACE(qInitResources_qmlcache_NodeCraftApp))
int QT_MANGLE_NAMESPACE(qCleanupResources_qmlcache_NodeCraftApp)() {
    return 1;
}

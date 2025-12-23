# Aura - Unreal Engine 5 ARPG Project

Aura is a top-down Action RPG (ARPG) built in Unreal Engine 5, demonstrating advanced C++ implementation and deep integration with the **Gameplay Ability System (GAS)**.

## 🚀 Key Features

- **Gameplay Ability System (GAS)**: Robust implementation of abilities, attributes, and gameplay tags.
- **Top-Down Combat**: Smooth character movement and camera logic for a classic ARPG feel.
- **AI System**: Enemy characters utilizing Behavior Trees and specialized Ability System Components.
- **Attribute Management**: Complex attribute sets including Vital, Primary, Secondary, and Resistance attributes.
- **Modular Design**: Extensible character hierarchy and combat interfaces.

## 🛠️ Architecture Highlights

### Core Components
- **GAS Integration**: Centralized `UAuraAbilitySystemComponent` and `UAuraAttributeSet`.
- **Character Hierarchy**: A scalable `ABaseCharacter` system branched into `AAuraCharacter` (Player) and `AEnemyCharacter` (AI).
- **Communication Flow**: Clean decoupling using Gameplay Tags and specialized Widget Controllers for UI.

## 📂 Project Structure

- `Source/Aura/Public/Character/`: Core character hierarchy and interfaces.
- `Source/Aura/Public/AbilitySystem/`: GAS implementation, including abilities, attributes, and tags.
- `Source/Aura/Public/UI/`: MVVM-inspired UI controllers for game state visualization.

---

> [!NOTE]
> This repository contains the **Source Code only**. Assets, binaries, and intermediate files have been excluded to keep the project lightweight and focus on technical implementation details.
